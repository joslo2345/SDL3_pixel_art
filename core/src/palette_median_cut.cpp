#include "pixelart/palette.hpp"

#include <algorithm>
#include <cstdint>

namespace pixelart {

namespace {

struct Box {
  std::vector<Color>::iterator begin;
  std::vector<Color>::iterator end;

  static uint8_t ChannelValue(const Color& c, int channel) {
    return channel == 0 ? c.r : channel == 1 ? c.g : c.b;
  }

  int ChannelRange(int channel) const {
    uint8_t lo = 255, hi = 0;
    for (auto it = begin; it != end; ++it) {
      const uint8_t v = ChannelValue(*it, channel);
      lo = std::min(lo, v);
      hi = std::max(hi, v);
    }
    return static_cast<int>(hi) - static_cast<int>(lo);
  }

  int WidestChannel(int& outRange) const {
    const int rr = ChannelRange(0);
    const int gr = ChannelRange(1);
    const int br = ChannelRange(2);
    if (rr >= gr && rr >= br) {
      outRange = rr;
      return 0;
    }
    if (gr >= rr && gr >= br) {
      outRange = gr;
      return 1;
    }
    outRange = br;
    return 2;
  }

  Color Average() const {
    uint64_t sumR = 0, sumG = 0, sumB = 0, sumA = 0;
    const size_t n = static_cast<size_t>(end - begin);
    for (auto it = begin; it != end; ++it) {
      sumR += it->r;
      sumG += it->g;
      sumB += it->b;
      sumA += it->a;
    }
    return Color{
        static_cast<uint8_t>(sumR / n),
        static_cast<uint8_t>(sumG / n),
        static_cast<uint8_t>(sumB / n),
        static_cast<uint8_t>(sumA / n),
    };
  }
};

}  // namespace

std::vector<Color> MedianCutPalette(const Image& lowRes, int k) {
  std::vector<Color> pixels;
  pixels.reserve(static_cast<size_t>(lowRes.Width()) * lowRes.Height());
  for (int y = 0; y < lowRes.Height(); ++y) {
    for (int x = 0; x < lowRes.Width(); ++x) {
      pixels.push_back(lowRes.At(x, y));
    }
  }

  if (pixels.empty() || k <= 0) {
    return {};
  }

  std::vector<Box> boxes;
  boxes.push_back(Box{pixels.begin(), pixels.end()});

  while (static_cast<int>(boxes.size()) < k) {
    int bestIdx = -1;
    int bestRange = 0;
    int bestChannel = 0;
    for (size_t i = 0; i < boxes.size(); ++i) {
      if (boxes[i].end - boxes[i].begin < 2) {
        continue;  // can't split a single pixel
      }
      int range = 0;
      const int channel = boxes[i].WidestChannel(range);
      if (range > bestRange) {
        bestRange = range;
        bestIdx = static_cast<int>(i);
        bestChannel = channel;
      }
    }
    if (bestIdx < 0) {
      break;  // no remaining box has more than one distinct color
    }

    Box box = boxes[static_cast<size_t>(bestIdx)];
    auto mid = box.begin + (box.end - box.begin) / 2;
    std::nth_element(box.begin, mid, box.end, [bestChannel](const Color& a, const Color& b) {
      return Box::ChannelValue(a, bestChannel) < Box::ChannelValue(b, bestChannel);
    });

    boxes[static_cast<size_t>(bestIdx)] = Box{box.begin, mid};
    boxes.push_back(Box{mid, box.end});
  }

  std::vector<Color> palette;
  palette.reserve(boxes.size());
  for (const Box& box : boxes) {
    palette.push_back(box.Average());
  }
  return palette;
}

}  // namespace pixelart
