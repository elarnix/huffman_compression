#include "crc32.hpp"
#include "doctest.h"
#include <string>

namespace {
std::uint32_t crc_of(const std::string &s) {
  CRC32 crc;
  for (char ch : s) {
    crc.update(static_cast<std::uint8_t>(ch));
  }
  return crc.value();
}
} // namespace

TEST_CASE("CRC32: classic test on the crc32 of 123456789") {
  CHECK(crc_of("123456789") == 0xcbf43926);
}

TEST_CASE("CRC32: a fresh CRC32 gives value 0") {
  CRC32 crc;
  CHECK(crc.value() == 0);
}

TEST_CASE("CRC32: value twice in a row gives the same result") {
  CRC32 crc;
  for (char ch : std::string("Ja miluju minecraft, ")) {
    crc.update(static_cast<std::uint8_t>(ch));
  }
  CHECK(crc.value() == crc.value());

  for (char ch : std::string("je to muj svet ve kterym jsem rad")) {
    crc.update(static_cast<std::uint8_t>(ch));
  }
  CHECK(crc.value() == 0xa32352e5);
}

TEST_CASE("CRC32: bytes above 127") {
  CHECK(crc_of(std::string("\xff")) == 0xff000000);
}

TEST_CASE("CRC32: testing all 256 bytes in a single string") {
  std::string s;
  for (int i = 0; i < 256; ++i) {
    s += static_cast<char>(i);
  }

  CHECK(crc_of(s) == 0x29058c73);
}
