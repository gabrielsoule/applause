#include "LatencyExtension.h"

#include <applause/core/PluginBase.h>

namespace applause {

void LatencyExtension::onHostReady() noexcept {
    host_latency_ =
        host_ ? static_cast<const clap_host_latency_t*>(host_->get_extension(host_, CLAP_EXT_LATENCY)) : nullptr;
}

void LatencyExtension::setLatency(uint32_t samples) noexcept {
    if (samples == latency_) return;
    latency_ = samples;
    if (active_ && host_ && host_->request_restart) host_->request_restart(host_);
}

void LatencyExtension::onActivate() noexcept {
    active_ = true;
    if (latency_ == announced_) return;

    // Only on a new value: a VST3 host can answer this by activating the plugin again
    announced_ = latency_;
    if (host_latency_ && host_latency_->changed) host_latency_->changed(host_);
}

uint32_t LatencyExtension::clap_get(const clap_plugin_t* plugin) noexcept {
    auto* ext = PluginBase::findExtension<LatencyExtension>(plugin);
    return ext ? ext->latency_ : 0;
}

}  // namespace applause
