// This is the source code of TrunkGram for Desktop.
//
// TrunkGram is built on the AyuGram Desktop base.
// https://github.com/AyuGram/AyuGramDesktop
#include "ayu/ui/trunk_snow_overlay.h"

#include <QPainter>
#include <QResizeEvent>
#include <cstdlib>
#include <cmath>

namespace AyuUi {

namespace {
constexpr auto kTickMs = 33;
constexpr auto kFlakeCount = 70;
constexpr auto kTrailLife = 0.5f;
constexpr auto kTrailPerMove = 3;

float frand(float min, float max) {
	return min + (max - min) * (float(std::rand()) / float(RAND_MAX));
}
} // namespace

TrunkSnowOverlay::TrunkSnowOverlay(QWidget *parent)
: Ui::RpWidget(parent) {
	setAttribute(Qt::WA_TransparentForMouseEvents);
	setAttribute(Qt::WA_NoSystemBackground);
	setAttribute(Qt::WA_TranslucentBackground);
	_timer.setInterval(kTickMs);
	QObject::connect(&_timer, &QTimer::timeout, this, [this] { tick(); });
	refillFlakes();
	hide();
}

void TrunkSnowOverlay::setEnabled(bool enabled) {
	if (_enabled == enabled) return;
	_enabled = enabled;
	if (_enabled) {
		refillFlakes();
		show();
		raise();
		_timer.start();
	} else {
		_timer.stop();
		hide();
	}
}

void TrunkSnowOverlay::setTrailEnabled(bool enabled) {
	_trailEnabled = enabled;
	if (!_trailEnabled) _trails.clear();
}

void TrunkSnowOverlay::refillFlakes() {
	_flakes.clear();
	if (width() <= 0 || height() <= 0) return;
	_flakes.reserve(kFlakeCount);
	for (auto i = 0; i != kFlakeCount; ++i) {
		Flake f;
		f.x = frand(0, width());
		f.y = frand(0, height());
		f.size = frand(1.4f, 4.2f);
		f.speed = frand(0.8f, 2.6f);
		f.drift = frand(-0.5f, 0.5f);
		f.alpha = frand(0.35f, 0.9f);
		_flakes.push_back(f);
	}
}

void TrunkSnowOverlay::cursorMoved(const QPoint &globalPos) {
	if (!_enabled || !_trailEnabled) return;
	const auto local = mapFromGlobal(globalPos);
	for (auto i = 0; i != kTrailPerMove; ++i) {
		Trail t;
		t.x = local.x() + frand(-14, 14);
		t.y = local.y() + frand(-14, 14);
		t.size = frand(1.6f, 4.0f);
		t.life = kTrailLife;
		_trails.push_back(t);
	}
}

void TrunkSnowOverlay::tick() {
	_phase += 0.12f;
	if (_phase > 6.28318f) _phase -= 6.28318f;
	_wind = std::sin(float(std::rand()) * 0.00001f) * 0.15f;
	for (auto &f : _flakes) {
		f.y += f.speed;
		f.x += f.drift + _wind;
		if (f.y > height() + 6) {
			f.y = -6;
			f.x = frand(0, width());
		}
		if (f.x < -6) f.x = width() + 6;
		if (f.x > width() + 6) f.x = -6;
	}
	const auto dt = kTickMs / 1000.0f;
	for (auto &t : _trails) {
		t.life -= dt;
		t.y += 1.2f;
	}
	_trails.erase(
		std::remove_if(
			_trails.begin(),
			_trails.end(),
			[](const Trail &t) { return t.life <= 0; }),
		_trails.end());
	update();
}

void TrunkSnowOverlay::paintEvent(QPaintEvent *) {
	if (!_enabled) return;
	auto p = QPainter(this);
	p.setRenderHint(QPainter::Antialiasing);
	p.setPen(Qt::NoPen);

	// TrunkGram: new year garland on the window top (blinking bulbs).
	const auto bulbs = (width() / 48) + 2;
	if (bulbs > 2) {
		const auto step = width() / float(bulbs - 1);
		const int colors[4][3] = {
			{ 255, 80, 80 },
			{ 255, 200, 90 },
			{ 120, 220, 130 },
			{ 120, 180, 255 },
		};
		p.setPen(QColor(200, 200, 200, 70));
		for (auto i = 0; i != bulbs; ++i) {
			const auto sag = 8.0f * std::sin(float(i) / float(bulbs - 1) * 3.14159f);
			const auto y = 10.0f + sag;
			if (i > 0) {
				const auto prevSag = 8.0f * std::sin(float(i - 1) / float(bulbs - 1) * 3.14159f);
				p.drawLine(
					QPointF((i - 1) * step, 10.0f + prevSag),
					QPointF(i * step, y));
			}
			const auto *rgb = colors[i % 4];
			const auto pulse = 0.55f + 0.45f * std::sin(_phase + float(i) * 0.8f);
			p.setBrush(QColor(rgb[0], rgb[1], rgb[2], int(pulse * 90)));
			p.drawEllipse(QPointF(i * step, y), 7.5, 7.5);
			p.setBrush(QColor(rgb[0], rgb[1], rgb[2], int(pulse * 255)));
			p.drawEllipse(QPointF(i * step, y), 4.5, 4.5);
		}
		p.setPen(Qt::NoPen);
	}

	for (const auto &f : _flakes) {
		p.setBrush(QColor(255, 255, 255, int(f.alpha * 255)));
		p.drawEllipse(QPointF(f.x, f.y), f.size / 2, f.size / 2);
	}
	for (const auto &t : _trails) {
		const auto a = std::max(0.0f, t.life / kTrailLife);
		p.setBrush(QColor(255, 255, 255, int(a * 230)));
		p.drawEllipse(QPointF(t.x, t.y), t.size / 2, t.size / 2);
	}
}

void TrunkSnowOverlay::resizeEvent(QResizeEvent *e) {
	Ui::RpWidget::resizeEvent(e);
	refillFlakes();
}

} // namespace AyuUi
