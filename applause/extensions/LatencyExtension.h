#pragma once

#include <clap/ext/latency.h>

#include <cstdint>

#include <applause/core/Extension.h>

namespace applause {

/**
 * @brief Allows the plugin to tell the host how many samples of latency the plugin adds to the device chain.
 *
 * setLatency() should, ideally, be called during the plugin's activate(). Otherwise, it may be called
 * from the main thread at any time. If it is called after activate(), the plugin must request a restart from the host
 * via host->request_restart() for the new latency value to take effect.
 */
class LatencyExtension : public IExtension {
public:
    static constexpr const char* ID = CLAP_EXT_LATENCY;

    const char* id() const override { return ID; }
    const void* getClapExtensionStruct() const override { return &clap_struct_; }

    /** [main-thread] */
    void setLatency(uint32_t samples) noexcept;

protected:
    void onHostReady() noexcept override;
    void onActivate() noexcept override;
    void onDeactivate() noexcept override { active_ = false; }

private:
    static uint32_t clap_get(const clap_plugin_t* plugin) noexcept;

    static constexpr clap_plugin_latency_t clap_struct_ = {.get = clap_get};

    const clap_host_latency_t* host_latency_ = nullptr;
    uint32_t latency_ = 0;
    uint32_t announced_ = 0;  // the value last passed to the host
    bool active_ = false;
};

}  // namespace applause
