// This is the source code of TrunkGram for Desktop.
//
// TrunkGram is built on the AyuGram Desktop base.
// https://github.com/AyuGram/AyuGramDesktop
#pragma once

#include <QObject>

namespace AyuUi {
class TrunkSnowOverlay;

// TrunkGram: global input filter for snow trail and click sounds.
class TrunkInputFilter : public QObject {
public:
	explicit TrunkInputFilter(TrunkSnowOverlay *overlay);

protected:
	bool eventFilter(QObject *object, QEvent *event) override;

private:
	TrunkSnowOverlay *_overlay;
};

// TrunkGram: access to the active snow overlay (set on main window create).
extern TrunkSnowOverlay *GlobalSnowOverlay;

} // namespace AyuUi
