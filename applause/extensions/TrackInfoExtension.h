#pragma once

#include <clap/ext/track-info.h>

#include <optional>
#include <string>

#include <applause/core/Extension.h>
#include <applause/graphics/Color.h>
#include <applause/util/thirdparty/rocket.hpp>

namespace applause {

struct TrackInfo {
    std::optional<std::string> name;
    std::optional<Color> color;
    int channel_count = 0;  ///< 0 when the host doesn't give an exact number
    std::string port_type;  ///< CLAP_PORT_MONO, CLAP_PORT_STEREO, ...; empty when the host doesn't say anything
    bool is_return = false;
    bool is_bus = false;
    bool is_master = false;
};

/**
 * @brief Tells the plugin about the track it is on.
 * The plugin can learn the name, color, channel layout, and whether it is a return track, a bus or the master.
 *
 * Other plugin standards (VST3, AU, AAX) may not support all the features  of this extension.
 * VST3 returns only the name and color, and only once the DAW sends them, which
 * can be after init is invoked.
 */
class TrackInfoExtension : public IExtension {
public:
    static constexpr const char* ID = CLAP_EXT_TRACK_INFO;

    const char* id() const override { return ID; }
    const void* getClapExtensionStruct() const override { return &clap_struct_; }

    bool hasHostSupport() const noexcept { return host_track_info_ != nullptr; }

    /** The latest info from the host, or nullopt until it has given any. [main-thread] */
    const std::optional<TrackInfo>& info() const noexcept { return info_; }

    /** Fires once after init if the host had info, then after every change the host reports. [main-thread] */
    rocket::signal<void(const TrackInfo&)> on_changed;

protected:
    void onHostReady() noexcept override;
    void onMainThread() noexcept override;

private:
    bool refresh() noexcept;
    static void clap_changed(const clap_plugin_t* plugin) noexcept;

    static constexpr clap_plugin_track_info_t clap_struct_ = {.changed = clap_changed};

    const clap_host_track_info_t* host_track_info_ = nullptr;
    std::optional<TrackInfo> info_;
    bool initial_signal_pending_ = false;
};

}  // namespace applause
