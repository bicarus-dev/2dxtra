#include <cstddef>
#include <d3d9.h>
#include <wrl/client.h>
#include "color_filter.h"
#include "../game.h"
#include "../log.h"

namespace iidxtra::color_filter
{
    namespace
    {
        Microsoft::WRL::ComPtr<IDirect3DPixelShader9> color_shader;
        IDirect3DDevice9* shader_device = nullptr;
        bool reported_unavailable = false;

        struct filter_state
        {
            IDirect3DPixelShader9* shader = nullptr;
            float constants[5][4] {};
            bool captured = false;
        };
        thread_local filter_state previous_filter;

        auto belongs_to_device(IDirect3DPixelShader9* shader, IDirect3DDevice9* device) -> bool
        {
            Microsoft::WRL::ComPtr<IDirect3DDevice9> owner;
            if (FAILED(shader->GetDevice(owner.GetAddressOf())))
                return false;

            // spice2x wraps the game device, but the shader returns the underlying device.
            Microsoft::WRL::ComPtr<IUnknown> owner_identity, device_identity;
            return SUCCEEDED(owner.As(&owner_identity)) &&
                   SUCCEEDED(device->QueryInterface(IID_PPV_ARGS(&device_identity))) &&
                   owner_identity.Get() == device_identity.Get();
        }

        auto report(const parameters* color, const char* message) -> void
        {
            if (color->report)
                color->report(message);
            else
                log::print("[Color Filter] {}", message);
        }
    }

    auto ready(IDirect3DDevice9* device) -> bool
    {
        return color_shader && shader_device == device;
    }

    auto prepare(IDirect3DDevice9* device) -> void
    {
        if (ready(device) || !bm2dx::addr->BM2D_RENDERER)
            return;

        // IIDX 33 owns the shader. Keep a reference only if it belongs to this device.
        color_shader.Reset();
        shader_device = nullptr;
        auto* renderer = reinterpret_cast<std::byte* (*)()>(bm2dx::addr->BM2D_RENDERER)();
        auto* shader = renderer ? *reinterpret_cast<IDirect3DPixelShader9**>(renderer + 98464) : nullptr;
        if (!shader || !belongs_to_device(shader, device))
        {
            // The game can publish its shader after its first Present.
            if (!reported_unavailable)
                log::print("[Color Filter] Native shader not ready; using native colors.");
            reported_unavailable = true;
            return;
        }

        color_shader = shader;
        shader_device = device;
        reported_unavailable = false;
    }

    auto begin_color_filter(IDirect3DDevice9* device, const parameters* color) -> void
    {
        if (!ready(device))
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

        result = device->SetPixelShader(color_shader.Get());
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
        // Native filter 8 packs its constants incorrectly; use the per-sprite callbacks instead.
        const auto vtable = *static_cast<void***>(sprite);
        using filter_fn = void (*)(IDirect3DDevice9*, const parameters*);
        using set_filter_fn = std::intptr_t (*)(void*, filter_fn, filter_fn, const parameters*);
        reinterpret_cast<set_filter_fn>(vtable[36])(sprite, begin_color_filter, end_color_filter, color);
    }

    auto shutdown() -> void
    {
        color_shader.Reset();
        shader_device = nullptr;
        reported_unavailable = false;
    }
}
