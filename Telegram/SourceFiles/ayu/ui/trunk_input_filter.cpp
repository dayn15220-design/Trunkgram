// This is the source code of TrunkGram for Desktop.
//
// TrunkGram is built on the AyuGram Desktop base.
// https://github.com/AyuGram/AyuGramDesktop
#include "ayu/ui/trunk_input_filter.h"

#include "ayu/ui/trunk_snow_overlay.h"
#include "ayu/ui/trunk_sounds.h"

#include <QEvent>
#include <QMouseEvent>

namespace AyuUi {

TrunkSnowOverlay *GlobalSnowOverlay = nullptr;

TrunkInputFilter::TrunkInputFilter(TrunkSnowOverlay *overlay)
: QObject(overlay)
, _overlay(overlay) {
}

bool TrunkInputFilter::eventFilter(QObject *object, QEvent *event) {
	switch (event->type()) {
	case QEvent::MouseMove: {
		if (_overlay && _overlay->enabled()) {
			const auto e = static_cast<QMouseEvent*>(event);
			_overlay->cursorMoved(e->globalPosition().toPoint());
		}
		break;
	}
	case QEvent::MouseButtonPress: {
		if (TrunkSound::enabled()) {
			TrunkSound::playClick();
		}
		break;
	}
	default: break;
	}
	return QObject::eventFilter(object, event);
}

} // namespace AyuUi
