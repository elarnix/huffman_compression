#pragma once

#include <cstdint>
class CRC32 {
public:
  void update(std::uint8_t byte);
  std::uint32_t value() const;

private:
  std::uint32_t state_ = 0xFFFFFFFF;
};
