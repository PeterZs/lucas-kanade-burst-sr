// SPDX-FileCopyrightText: 2026 RawLens contributors
// SPDX-License-Identifier: Apache-2.0
#pragma once
// Exposure brackets (2026-12-28). A short frame at -3 / -6 EV holds 1/8 / 1/64 of the light: it only tells something where the
// reference is blown. So the frames of the reference's exposure (and longer) are merged like any burst, and the short ones
// fill the bright areas afterwards: aligned on both frames cut at the longer one's clip, blended by how close to the clip the
// reference is.
#include <array>
#include <functional>
#include <string>
#include <vector>

#include "lkrl_full.h"

namespace lkrl {
struct ShortFrame {
  RawFrame frame;
  float exposure = 1;   // relative to the reference, < 1; measured on the pictures by FillHighlights
};
struct HighlightFill {
  int W = 0, H = 0;                    // sensor size of the frames
  const int* cfa = nullptr;            // LibRaw codes of the 2 x 2 cell
  const float* black = nullptr;
  float white = 1, clip = 0.98f;
  std::array<float, 3> wb{1, 1, 1};
  float noise_a = 0, noise_b = 0;      // of the reference, normalised units
  float x0 = 0, y0 = 0, rw = 0, rh = 0;   // sensor rectangle the output shows
  int threads = 4;
  std::function<bool(float* rgb, int w, int h, float clip)> rebuild;   // FullParams::rebuild_highlights
};
struct HighlightFillStats {
  float white = 1;                     // highest level written
  int tiles = 0;                       // areas filled, of `all`
  int all = 0;
  double ms = 0;
  int conflicts = 0;                   // cells whose short frames do not fit the reference (movement, flicker)
  int blown = 0;                       // px blown even in the shortest frame
  std::string log;
};
// rgb: the merged picture (interleaved, reference units), out_w x out_h. False: nothing was bright enough.
bool FillHighlights(const RawFrame& reference, std::vector<ShortFrame> shorts, const HighlightFill& f, float* rgb, int out_w, int out_h,
                    HighlightFillStats* stats);
}  // namespace lkrl
