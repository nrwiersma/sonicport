#include "w5500_link_monitor.h"

#ifdef USE_ESP32

#include "esphome/core/log.h"

#ifdef USE_ETHERNET
#include "esphome/components/ethernet/ethernet_component.h"
#endif

namespace esphome::w5500_link_monitor {

// The PHYCFGR register sits in the common register block. A read in variable
// data length mode has a zero control byte.
static constexpr uint16_t W5500_PHYCFGR_ADDR = 0x002E;
static constexpr uint8_t W5500_CONTROL_READ_COMMON = 0x00;
static constexpr uint8_t W5500_PHYCFGR_LNK_BIT = 0x01;

static const char *const TAG = "w5500_link_monitor";

void W5500LinkMonitor::setup() {
  // The poller stays idle until start() is called, so it never competes with
  // the ethernet component for the SPI bus.
  this->stop_poller();
}

void W5500LinkMonitor::start() {
  if (this->active_) {
    ESP_LOGW(TAG, "start() called twice; ignoring");
    return;
  }
#ifdef USE_ETHERNET
  if (ethernet::global_eth_component != nullptr && ethernet::global_eth_component->is_enabled()) {
    ESP_LOGE(TAG, "Start refused: ethernet component is already enabled");
    return;
  }
#endif

  spi_bus_config_t buscfg = {};
  buscfg.mosi_io_num = this->mosi_pin_;
  buscfg.miso_io_num = this->miso_pin_;
  buscfg.sclk_io_num = this->clk_pin_;
  buscfg.quadwp_io_num = -1;
  buscfg.quadhd_io_num = -1;
  buscfg.max_transfer_sz = 0;
  esp_err_t err = spi_bus_initialize(this->interface_, &buscfg, SPI_DMA_CH_AUTO);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "spi_bus_initialize failed: %s", esp_err_to_name(err));
    this->mark_failed();
    return;
  }

  spi_device_interface_config_t devcfg = {};
  devcfg.command_bits = 16;
  devcfg.address_bits = 8;
  devcfg.mode = 0;
  devcfg.clock_speed_hz = static_cast<int>(this->clock_speed_);
  devcfg.spics_io_num = this->cs_pin_;
  devcfg.queue_size = 1;
  err = spi_bus_add_device(this->interface_, &devcfg, &this->spi_handle_);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "spi_bus_add_device failed: %s", esp_err_to_name(err));
    spi_bus_free(this->interface_);
    this->mark_failed();
    return;
  }

  this->active_ = true;
  this->start_poller();
}

bool W5500LinkMonitor::read_phycfgr_(uint8_t *out) {
  spi_transaction_t trans = {};
  trans.flags = SPI_TRANS_USE_RXDATA;
  trans.cmd = W5500_PHYCFGR_ADDR;
  trans.addr = W5500_CONTROL_READ_COMMON;
  trans.length = 8;
  if (spi_device_polling_transmit(this->spi_handle_, &trans) != ESP_OK) {
    return false;
  }
  *out = trans.rx_data[0];
  return true;
}

void W5500LinkMonitor::update() {
  if (!this->active_) {
    return;
  }

  uint8_t phycfgr;
  if (!this->read_phycfgr_(&phycfgr)) {
    ESP_LOGW(TAG, "Failed to read PHYCFGR");
    return;
  }
  if ((phycfgr & W5500_PHYCFGR_LNK_BIT) == 0) {
    return;
  }

  ESP_LOGD(TAG, "Link detected (PHYCFGR=0x%02X)", phycfgr);

  // Release the bus before the callback, so a deferred or missing restart
  // does not leave the SPI host claimed.
  this->active_ = false;
  this->stop_poller();
  spi_bus_remove_device(this->spi_handle_);
  this->spi_handle_ = nullptr;
  spi_bus_free(this->interface_);
  this->link_up_callback_.call();
}

void W5500LinkMonitor::dump_config() {
  ESP_LOGCONFIG(TAG,
                "W5500 Link Monitor:\n"
                "  Interface: spi%d\n"
                "  Clock Speed: %" PRIu32 " MHz\n"
                "  CLK Pin: GPIO%u\n"
                "  MISO Pin: GPIO%u\n"
                "  MOSI Pin: GPIO%u\n"
                "  CS Pin: GPIO%u",
                this->interface_ == SPI3_HOST ? 3 : 2, this->clock_speed_ / 1000000, this->clk_pin_,
                this->miso_pin_, this->mosi_pin_, this->cs_pin_);
  LOG_UPDATE_INTERVAL(this);
}

}  // namespace esphome::w5500_link_monitor

#endif  // USE_ESP32
