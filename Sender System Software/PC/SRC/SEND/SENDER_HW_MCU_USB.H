#ifndef SENDER_HW_MCU_USB_H_DECLARED
#define SENDER_HW_MCU_USB_H_DECLARED

#include <stddef.h>
#include <stdint.h>
#include <string>
#include <vector>

#include "SENDER_HW_IF.H"
#include "SENDER_HW_PROTOCOL.H"

class Sender_hw_mcu_usb : public Sender_hw_if
{
  public:
    Sender_hw_mcu_usb(const char* port_name, uint32_t baud_rate);
    virtual ~Sender_hw_mcu_usb();

    virtual bool init();
    virtual bool close();

    virtual bool set_timing(uint16_t clk0t_us, uint16_t clk0h_us,
                            uint16_t clk1t_us);
    virtual bool start_clock(Sender_fill_mode fill = SENDER_FILL_IDLE,
                             bool bridge_enable = true);
    virtual bool soft_start_clock(Sender_fill_mode fill = SENDER_FILL_IDLE);
    virtual bool stop_clock();
    virtual bool set_scope(bool on);

    virtual bool send_bytes(uint16_t repeat_count, uint8_t byte_value,
                            const char* info_tag);
    virtual bool send_packet(const uint8_t* data, size_t size,
                             const char* info_tag);
    virtual bool send_raw_bytes(const uint8_t* data, size_t size,
                  const char* info_tag);
    virtual bool send_raw_bytes_stretched(const uint8_t* data, size_t size,
                        size_t stretch_byte_index,
                        uint16_t clk0t_us, uint16_t clk0h_us,
                        const char* info_tag);
    virtual bool send_raw_bytes_timed(const uint8_t* data, size_t size,
                      uint16_t bit_index1, uint16_t clk0t1_us,
                      uint16_t clk0h1_us, uint16_t bit_index2,
                      uint16_t clk0t2_us, uint16_t clk0h2_us,
                      const char* info_tag);
    virtual bool send_stretched_byte(uint16_t clk0t_us, uint16_t clk0h_us,
                                     uint8_t byte_value,
                                     const char* info_tag);
    virtual bool send_special(uint8_t special_id);

    virtual bool set_gen_out(uint8_t value);
    virtual bool set_output_enable(bool enabled);
    virtual bool get_gen_in(uint8_t& gen1, uint8_t& gen2);

    virtual bool get_status(Sender_hw_status& status);
    virtual bool get_stats(Sender_hw_stats& stats);
    virtual bool reset_stats();
    virtual bool reset_device();

    /* Returns raw SHP_CMD_GET_INFO payload from the MCU. */
    bool get_info(std::vector<uint8_t>& info_payload);
    bool get_mcu_version(uint32_t& version);
    /* Runs the MCU 4 MHz reference frequency test (takes about 1 s).
       pass is true if the MCU measured 4 MHz +/- 200 Hz. */
    bool freq_test(bool& pass, uint32_t& freq_hz);

    /* Helpers used by host and test code for frame handling. */
    static uint16_t crc16_ccitt(const uint8_t* data, size_t size);
    static std::vector<uint8_t> build_frame(uint8_t sof, uint8_t cmd,
                                            uint8_t seq,
                                            const uint8_t* payload,
                                            uint16_t payload_len);

  private:
    bool write_all(const uint8_t* data, size_t size);
    bool read_exact(uint8_t* data, size_t size, uint32_t timeout_ms);
    bool send_command_wait_response(uint8_t cmd, const uint8_t* payload,
                                    uint16_t payload_len,
                                    std::vector<uint8_t>& out_payload,
                                    uint8_t& out_status,
                                    uint32_t timeout_ms = 1000);
    bool send_chunked_commit(const uint8_t* data, size_t size,
                 uint8_t append_cmd, uint8_t commit_cmd,
                 const uint8_t* commit_payload = nullptr,
                 uint16_t commit_payload_len = 0);

  private:
    std::string m_port_name;
    uint32_t m_baud_rate;
    uint8_t m_seq;
    bool m_open;
    void* m_handle;
};

#endif /* SENDER_HW_MCU_USB_H_DECLARED */
