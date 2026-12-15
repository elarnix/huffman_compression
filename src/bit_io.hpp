#pragma once
#include <cstdint>
#include <ostream>

class BitWriter {
public:
  explicit BitWriter(std::ostream &out);
  void write_bit(int bit);
  void write_bits(std::uint64_t value, int count);
  void flush();

private:
  std::ostream &out_;
  int filled_ = 0;
  std::uint8_t current_ = 0;
};
