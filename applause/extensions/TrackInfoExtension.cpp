#include "TrackInfoExtension.h"

#include <applause/core/PluginBase.h>

#include <cstring>
#include <utility>

namespace applause {

void TrackInfoExtension::onHostReady() noexcept {
    host_track_info_ = nullptr;
    if (!host_) return;

    auto* ext = static_cast<const clap_host_track_info_t*>(host_->get_extension(host_, CLAP_EXT_TRACK_INFO));
    if (ext && ext->get) host_track_info_ = ext;

    if (refresh()) {
        initial_signal_pending_ = true;
        host_->request_callback(host_);
    }
}

void TrackInfoExtension::onMainThread() noexcept {
    if (std::exchange(initial_signal_pending_, false) && info_) on_changed(*info_);
}

void TrackInfoExtension::clap_changed(const clap_plugin_t* plugin) noexcept {
    auto* ext = PluginBase::findExtension<TrackInfoExtension>(plugin);
    if (ext && ext->refresh()) {
        ext->initial_signal_pending_ = false;
        ext->on_changed(*ext->info_);
    }
}

bool TrackInfoExtension::refresh() noexcept {
    clap_track_info_t raw{};
    if (!host_track_info_ || !host_track_info_->get(host_, &raw)) return false;

    TrackInfo info;
    if (raw.flags & CLAP_TRACK_INFO_HAS_TRACK_NAME) info.name.emplace(raw.name, strnlen(raw.name, CLAP_NAME_SIZE));
    if (raw.flags & CLAP_TRACK_INFO_HAS_TRACK_COLOR) {
        const auto& c = raw.color;
        info.color = Color::fromARGB(uint32_t{c.alpha} << 24 | uint32_t{c.red} << 16 | uint32_t{c.green} << 8 | c.blue);
    }
    if (raw.flags & CLAP_TRACK_INFO_HAS_AUDIO_CHANNEL) {
        info.channel_count = raw.audio_channel_count;
        if (raw.audio_port_type) info.port_type = raw.audio_port_type;
    }
    info.is_return = raw.flags & CLAP_TRACK_INFO_IS_FOR_RETURN_TRACK;
    info.is_bus = raw.flags & CLAP_TRACK_INFO_IS_FOR_BUS;
    info.is_master = raw.flags & CLAP_TRACK_INFO_IS_FOR_MASTER;
    info_ = std::move(info);
    return true;
}

}  // namespace applause
