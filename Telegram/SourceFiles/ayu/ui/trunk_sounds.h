// This is the source code of TrunkGram for Desktop.
//
// TrunkGram is built on the AyuGram Desktop base.
// https://github.com/AyuGram/AyuGramDesktop
#pragma once

#include <QString>

namespace TrunkSound {

// TrunkGram: tiny OpenAL player for UI click sounds (local only).
void init();
void setEnabled(bool enabled);
[[nodiscard]] bool enabled();
void playClick();

} // namespace TrunkSound
