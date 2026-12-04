// This is the source code of TrunkGram for Desktop.
//
// TrunkGram is built on the AyuGram Desktop base.
// https://github.com/AyuGram/AyuGramDesktop
#include "ayu/ui/trunk_sounds.h"

#include "ayu/ayu_settings.h"

#include <QDir>
#include <QFile>
#include <QProcess>
#include <QStandardPaths>

namespace TrunkSound {
namespace {

bool g_enabled = false;
bool g_ready = false;
QString g_wavPath;

bool prepareWav() {
	if (g_ready) return true;
	const auto temp = QStandardPaths::writableLocation(
		QStandardPaths::TempLocation);
	g_wavPath = temp + u"/trunkgram_click.wav"_q;
	if (QFile::copy(u":/sounds/click.wav"_q, g_wavPath)
		|| QFile::exists(g_wavPath)) {
		g_ready = true;
	}
	return g_ready;
}

} // namespace

void init() {
	prepareWav();
}

void setEnabled(bool enabled) {
	g_enabled = enabled;
}

bool enabled() {
	return g_enabled;
}

void playClick() {
	if (!AyuSettings::getInstance().clickSoundsEnabled()) return;
	if (!prepareWav()) return;
	QProcess::startDetached(u"paplay"_q, { g_wavPath });
	fprintf(stderr, "trunksound: click played -> %s\n", g_wavPath.toUtf8().constData());
}

} // namespace TrunkSound