#pragma once

#include <cstddef>
#include <cstdint>

namespace roo_display::esp32s3_dma::internal {

/// Maps RGB565 signals onto the SDK panel, optionally swapping the byte lanes.
template <typename Panel, typename Config>
void SetPanelPins(Panel& cfg, const Config& config) {
  // ESP-IDF 6 uses gpio_num_t here. Older panels use int.
  using Pin = decltype(cfg.hsync_gpio_num);
  cfg.hsync_gpio_num = static_cast<Pin>(config.hsync);
  cfg.vsync_gpio_num = static_cast<Pin>(config.vsync);
  cfg.de_gpio_num = static_cast<Pin>(config.de);
  cfg.pclk_gpio_num = static_cast<Pin>(config.pclk);

  const int8_t pins[] = {config.b0, config.b1, config.b2, config.b3,
                         config.b4, config.g0, config.g1, config.g2,
                         config.g3, config.g4, config.g5, config.r0,
                         config.r1, config.r2, config.r3, config.r4};
  for (size_t i = 0; i < 16; ++i) {
    cfg.data_gpio_nums[i] = static_cast<Pin>(pins[config.bswap ? i ^ 8 : i]);
  }

  cfg.disp_gpio_num = static_cast<Pin>(-1);
}

}  // namespace roo_display::esp32s3_dma::internal
