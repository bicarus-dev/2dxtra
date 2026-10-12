#include <cstddef>
#include <cstring>
#include <d3d9.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include "color_filter.h"
#include "../game.h"
#include "../log.h"

namespace iidxtra::color_filter
{
    namespace
    {
        Microsoft::WRL::ComPtr<ID3DBlob> shader_bytecode;
        Microsoft::WRL::ComPtr<IDirect3DPixelShader9> color_shader;
        IDirect3DDevice9* shader_device = nullptr;
        std::string compilation_error;

        struct filter_state
        {
            IDirect3DPixelShader9* shader = nullptr;
            float constants[5][4] {};
            bool captured = false;
        };
        thread_local filter_state previous_filter;

        auto report(const parameters* color, const std::string& message) -> void
        {
            if (color->report)
                color->report(message);
            else
                log::print("[Color Filter] {}", message);
        }

        auto get_shader(IDirect3DDevice9* device, const parameters* color) -> IDirect3DPixelShader9*
        {
            // Native initialization can stop at a broken, unrelated shader before reaching HLS.
            // Compile the game's HLS source independently and keep ownership of our shader.
            if (!shader_bytecode && compilation_error.empty())
            {
                const auto* source = reinterpret_cast<const char*>(bm2dx::addr->HLS_SHADER_SOURCE);
                if (!source)
                    compilation_error = "Colorization shader source is unavailable for this game build.";
                else
                {
                    Microsoft::WRL::ComPtr<ID3DBlob> errors;
                    const auto result = D3DCompile(source, std::strlen(source), "IIDX HLS", nullptr, nullptr,
                        "HSVPixelShader", "ps_2_b", 0, 0, shader_bytecode.GetAddressOf(), errors.GetAddressOf());
                    if (FAILED(result))
                        compilation_error = fmt::format("Cannot compile colorization shader ({:#010x}): {}",
                            static_cast<unsigned>(result),
                            errors ? static_cast<const char*>(errors->GetBufferPointer()) : "No compiler details.");
                }
            }
            if (!compilation_error.empty())
            {
                report(color, compilation_error);
                return nullptr;
            }
            if (shader_device != device || !color_shader)
            {
                color_shader.Reset();
                shader_device = nullptr;
                const auto result = device->CreatePixelShader(
                    static_cast<const DWORD*>(shader_bytecode->GetBufferPointer()), color_shader.GetAddressOf());
                if (FAILED(result))
                {
                    report(color, fmt::format("Cannot create colorization shader ({:#010x}).",
                        static_cast<unsigned>(result)));
                    return nullptr;
                }
                // D3D9 pixel shaders survive Reset; recreate only when the device changes.
                shader_device = device;
            }
            return color_shader.Get();
        }
    }

    auto begin_color_filter(IDirect3DDevice9* device, const parameters* color) -> void
    {
        auto* shader = get_shader(device, color);
        if (!shader)
            return;

        auto result = device->GetPixelShader(&previous_filter.shader);
        if (SUCCEEDED(result))
            result = device->GetPixelShaderConstantF(0, &previous_filter.constants[0][0], 5);
        if (FAILED(result))
        {
            if (previous_filter.shader)
                previous_filter.shader->Release();
            previous_filter = {};
            report(color, "Cannot capture colorization shader state.");
            return;
        }

        previous_filter.captured = true;
        float constants[5][4] {
            {},
            {color->hue, 0, 0, 0},
            {color->saturation, 0, 0, 0},
            {color->lightness, 0, 0, 0},
            {color->relative ? 1.0f : 0.0f, 0, 0, 0}
        };
        if (!color->clear_additive)
            for (unsigned i = 0; i < 4; ++i)
                constants[0][i] = previous_filter.constants[0][i];

        result = device->SetPixelShader(shader);
        if (SUCCEEDED(result))
            result = device->SetPixelShaderConstantF(0, &constants[0][0], 5);
        if (FAILED(result))
        {
            end_color_filter(device, color);
            report(color, "Cannot apply colorization shader.");
        }
    }

    auto end_color_filter(IDirect3DDevice9* device, const parameters* color) -> void
    {
        if (!previous_filter.captured)
            return;

        const auto shader_result = device->SetPixelShader(previous_filter.shader);
        const auto constants_result = device->SetPixelShaderConstantF(0, &previous_filter.constants[0][0], 5);
        if (previous_filter.shader)
            previous_filter.shader->Release();
        previous_filter = {};
        if (FAILED(shader_result) || FAILED(constants_result))
            report(color, "Cannot restore colorization shader state.");
    }

    auto apply(void* sprite, const parameters* color) -> void
    {
        // Per-sprite callbacks give us explicit HLS constants and restore the previous shader.
        const auto vtable = *static_cast<void***>(sprite);
        using filter_fn = void (*)(IDirect3DDevice9*, const parameters*);
        using set_filter_fn = std::intptr_t (*)(void*, filter_fn, filter_fn, const parameters*);
        reinterpret_cast<set_filter_fn>(vtable[36])(sprite, begin_color_filter, end_color_filter, color);
    }

    auto shutdown() -> void
    {
        color_shader.Reset();
        shader_device = nullptr;
        shader_bytecode.Reset();
        compilation_error.clear();
    }
}
