// This is the source code of TrunkGram for Desktop.
//
// TrunkGram is built on the AyuGram Desktop base.
// https://github.com/AyuGram/AyuGramDesktop
#include "ayu/ui/settings/settings_trunk_features.h"

#include "ayu/ui/settings/settings_main.h"
#include "ayu/ui/settings/ayu_builder.h"
#include "ayu/ui/trunk_input_filter.h"
#include "ayu/ui/trunk_snow_overlay.h"
#include "ayu/ui/trunk_sounds.h"
#include "ayu/ayu_settings.h"
#include "lang_auto.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "styles/style_ayu_settings.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "ui/widgets/labels.h"
#include "ui/widgets/buttons.h"
#include "ui/wrap/vertical_layout.h"
#include "window/themes/window_theme.h"
#include "window/window_session_controller.h"

#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QStandardPaths>

namespace Settings {

using namespace Builder;

namespace {

constexpr auto kThemesFolder = "/home/trunkist/Desktop/TrunkGram-themes";

// TrunkGram: apply an embedded theme with one click (native Apply cycle).
void ApplyTrunkTheme(const QString &resource, const QString &tempName) {
	const auto path = QStandardPaths::writableLocation(
		QStandardPaths::TempLocation) + '/' + tempName;
	QFile::remove(path);
	if (!QFile::copy(resource, path)) {
		return;
	}
	Window::Theme::Apply(path);
	Window::Theme::KeepApplied();
}

void BuildThemes(SectionBuilder &builder) {
	const auto controller = builder.controller();

	builder.addSubsectionTitle(tr::ayu_TrunkThemesHeader());

	struct Preset {
		QString name;
		QString resource;
		QString file;
	};
	const auto presets = std::vector<Preset>{
		{ u"Noir"_q, u":/gui/themes/noir.tdesktop-theme"_q,
			u"trunk-noir.tdesktop-theme"_q },
		{ u"Graphite"_q, u":/gui/themes/graphite.tdesktop-theme"_q,
			u"trunk-graphite.tdesktop-theme"_q },
		{ u"Contrast"_q, u":/gui/themes/contrast.tdesktop-theme"_q,
			u"trunk-contrast.tdesktop-theme"_q },
		{ u"Snow"_q, u":/gui/themes/snow.tdesktop-theme"_q,
			u"trunk-snow.tdesktop-theme"_q },
		{ u"Winter"_q, u":/gui/themes/winter.tdesktop-theme"_q,
			u"trunk-winter.tdesktop-theme"_q },
	};
	for (const auto &preset : presets) {
		builder.addButton({
			.id = u"trunk/theme/" + preset.file,
			.title = rpl::single(preset.name),
			.icon = { &st::menuIconPalette },
			.onClick = [=] {
				ApplyTrunkTheme(preset.resource, preset.file);
			},
		});
	}

	builder.addButton({
		.id = u"trunk/theme/reset"_q,
		.title = tr::ayu_TrunkThemesReset(),
		.icon = { &st::menuIconLeaveAttention },
		.onClick = [=] {
			Window::Theme::ApplyDefaultWithPath(QString());
			Window::Theme::KeepApplied();
		},
	});

	builder.addSkip();
	builder.addDivider();
	builder.addSkip();

	builder.add([](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		return {
			.widget = object_ptr<Ui::FlatLabel>(
				ctx.container,
				tr::ayu_TrunkThemesHint(),
				st::centeredBoxLabel),
			.align = style::al_top,
		};
	});

	builder.addSkip();

	builder.addButton({
		.id = u"trunk/themes/open"_q,
		.title = tr::ayu_TrunkThemesOpen(),
		.icon = { &st::menuIconSettings },
		.label = rpl::single(QString(kThemesFolder)),
		.onClick = [=] {
			QDesktopServices::openUrl(
				QUrl(u"file://"_q + QString(kThemesFolder)));
		},
	});

	builder.addSkip();
}

void BuildNewYear(SectionBuilder &builder) {
	builder.addSubsectionTitle(tr::ayu_TrunkNewYearHeader());

	auto ayu = AyuBuilder::AyuSectionBuilder(builder);
	ayu.addToggle({
		.id = u"trunk/newYearMode"_q,
		.title = tr::ayu_TrunkNewYearMode(),
		.getter = [=] {
			return AyuSettings::getInstance().newYearMode();
		},
		.setter = [=](bool enabled) {
			AyuSettings::getInstance().setNewYearMode(enabled);
			if (AyuUi::GlobalSnowOverlay) {
				AyuUi::GlobalSnowOverlay->setEnabled(enabled);
			}
		},
	});
	ayu.addToggle({
		.id = u"trunk/clickSounds"_q,
		.title = tr::ayu_TrunkClickSounds(),
		.getter = [=] {
			return AyuSettings::getInstance().clickSoundsEnabled();
		},
		.setter = [=](bool enabled) {
			AyuSettings::getInstance().setClickSoundsEnabled(enabled);
			TrunkSound::setEnabled(enabled);
		},
	});

	builder.add([](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		return {
			.widget = object_ptr<Ui::FlatLabel>(
				ctx.container,
				tr::ayu_TrunkNewYearHint(),
				st::centeredBoxLabel),
			.align = style::al_top,
		};
	});

	builder.addSkip();
}

} // namespace

const auto kMeta = BuildHelper({
	.id = TrunkFeatures::Id(),
	.parentId = AyuMain::Id(),
	.title = &tr::ayu_TrunkFeaturesHeader,
	.icon = &st::menuIconSettings,
}, [](SectionBuilder &builder) {
	builder.add([](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		return {
			.widget = object_ptr<Ui::FlatLabel>(
				ctx.container,
				tr::ayu_TrunkAboutDescription(),
				st::centeredBoxLabel),
			.align = style::al_top,
		};
	});

	builder.addSkip();
	builder.addDivider();
	builder.addSkip();

	BuildThemes(builder);

	builder.addSkip();
	builder.addDivider();
	builder.addSkip();

	BuildNewYear(builder);
});

rpl::producer<QString> TrunkFeatures::title() {
	return rpl::single(QString(""));
}

TrunkFeatures::TrunkFeatures(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void TrunkFeatures::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type TrunkFeaturesId() {
	return TrunkFeatures::Id();
}

} // namespace Settings
