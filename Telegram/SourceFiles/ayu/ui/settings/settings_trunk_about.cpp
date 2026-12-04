// This is the source code of TrunkGram for Desktop.
//
// TrunkGram is built on the AyuGram Desktop base.
// https://github.com/AyuGram/AyuGramDesktop
#include "ayu/ui/settings/settings_trunk_about.h"

#include "lang_auto.h"
#include "core/version.h"
#include "settings/sections/settings_main.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "styles/style_ayu_settings.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "ui/widgets/labels.h"
#include "ui/widgets/buttons.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"

#include <QDesktopServices>

namespace Settings {

using namespace Builder;

namespace {

const auto kMeta = BuildHelper({
	.id = TrunkAbout::Id(),
	.parentId = MainId(),
	.title = &tr::ayu_TrunkAbout,
	.icon = &st::menuIconInfo,
}, [](SectionBuilder &builder) {
	const auto controller = builder.controller();

	builder.add([](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		return {
			.widget = object_ptr<Ui::FlatLabel>(
				ctx.container,
				rpl::single(
					QString("TrunkGram v")
					+ QString::fromLatin1(AppVersionStr)),
				st::boxTitle),
			.align = style::al_top,
		};
	});

	builder.addSkip();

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

	builder.addSubsectionTitle(tr::ayu_TrunkAboutSource());

	builder.addButton({
		.id = u"trunk/ayugram"_q,
		.title = tr::ayu_TrunkAboutSource(),
		.icon = { &st::menuIconInfo },
		.label = rpl::single(QString("github.com/AyuGram")),
		.onClick = [=] {
			QDesktopServices::openUrl(
				QString("https://github.com/AyuGram/AyuGramDesktop"));
		},
	});

	builder.addButton({
		.id = u"trunk/telegram"_q,
		.title = tr::ayu_TrunkAboutUpstream(),
		.icon = { &st::menuIconInfo },
		.label = rpl::single(QString("github.com/telegramdesktop")),
		.onClick = [=] {
			QDesktopServices::openUrl(
				QString("https://github.com/telegramdesktop/tdesktop"));
		},
	});

	builder.addSkip();
	builder.addDivider();
	builder.addSkip();

	builder.addSubsectionTitle(tr::ayu_TrunkAboutLicense());

	builder.add([](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		return {
			.widget = object_ptr<Ui::FlatLabel>(
				ctx.container,
				tr::ayu_TrunkAboutLicenseText(),
				st::centeredBoxLabel),
			.align = style::al_top,
		};
	});

	builder.addButton({
		.id = u"trunk/license"_q,
		.title = tr::ayu_TrunkAboutLicense(),
		.icon = { &st::menuIconInfo },
		.label = rpl::single(QString("GNU GPL v3")),
		.onClick = [=] {
			QDesktopServices::openUrl(
				QString("https://github.com/AyuGram/AyuGramDesktop/blob/dev/LICENSE"));
		},
	});

	builder.addSkip();
});

} // namespace

rpl::producer<QString> TrunkAbout::title() {
	return rpl::single(QString(""));
}

TrunkAbout::TrunkAbout(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void TrunkAbout::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type TrunkAboutId() {
	return TrunkAbout::Id();
}

} // namespace Settings
