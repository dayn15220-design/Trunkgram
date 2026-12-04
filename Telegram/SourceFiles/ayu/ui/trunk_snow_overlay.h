// This is the source code of TrunkGram for Desktop.
//
// TrunkGram is built on the AyuGram Desktop base.
// https://github.com/AyuGram/AyuGramDesktop
#pragma once

#include "ui/rp_widget.h"
#include <QTimer>
#include <vector>

namespace AyuUi {

// TrunkGram: ambient snowfall + blizzard cursor trail (local visual only).
class TrunkSnowOverlay : public Ui::RpWidget {
public:
	explicit TrunkSnowOverlay(QWidget *parent);

	void setEnabled(bool enabled);
	void setTrailEnabled(bool enabled);
	[[nodiscard]] bool enabled() const { return _enabled; }
	void cursorMoved(const QPoint &globalPos);

protected:
	void paintEvent(QPaintEvent *e) override;
	void resizeEvent(QResizeEvent *e) override;

private:
	struct Flake {
		float x = 0;
		float y = 0;
		float size = 0;
		float speed = 0;
		float drift = 0;
		float alpha = 0;
	};
	struct Trail {
		float x = 0;
		float y = 0;
		float size = 0;
		float life = 0;
	};

	void refillFlakes();
	void tick();

	QTimer _timer;
	std::vector<Flake> _flakes;
	std::vector<Trail> _trails;
	bool _enabled = false;
	bool _trailEnabled = true;
	float _wind = 0;
	float _phase = 0;
};

} // namespace AyuUi
