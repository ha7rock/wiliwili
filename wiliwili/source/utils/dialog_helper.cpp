//
// Created by fang on 2023/1/6.
//

#include <borealis/views/dialog.hpp>
#include "utils/dialog_helper.hpp"
#include "utils/config_helper.hpp"

using namespace brls::literals;

void DialogHelper::showDialog(const std::string& msg) {
    auto dialog = new brls::Dialog(msg);
    dialog->addButton("hints/ok"_i18n, []() {});
    dialog->open();
}

void DialogHelper::showCancelableDialog(const std::string& msg, std::function<void(void)> cb) {
    auto dialog = new brls::Dialog(msg);
    dialog->addButton("hints/cancel"_i18n, []() {});
    dialog->addButton("hints/ok"_i18n, [cb]() { cb(); });
    dialog->open();
}

/// 检查本地是否存在登录信息，非联网检查
bool DialogHelper::checkLogin() {
    if (!ProgramConfig::instance().hasLoginInfo()) {
        DialogHelper::showDialog("wiliwili/home/common/no_login"_i18n);
        return false;
    }
    return true;
}

/// 退出应用提示
void DialogHelper::quitApp(bool restart) {
#if defined(TVOS)
    // WP10: tvOS 上整体短路为 no-op。设置项(主题/语言/缩放/键位/繁简等)变更会调本函数,
    // 原本弹"设置将在下次启动生效"对话框并在确认后 exitToHomeMode()+quit() 重启应用;
    // tvOS 不允许 App 主动退出/重启(Apple HIG), quit() 会卡死白屏(见 borealis 0006),
    // 且 0002 已把该分支的 OK 回调编译为空 -> 只剩一个"点了没反应"的死对话框。
    // 这里整体短路: 设置已保存, 仅用 toast 提示将于下次手动启动后生效, 不弹对话框、不 quit。
    (void)restart;
    brls::Application::notify("wiliwili/setting/quit_hint"_i18n);
#else
    auto dialog = new brls::Dialog("wiliwili/setting/quit_hint"_i18n);
    dialog->addButton("hints/ok"_i18n, [restart]() {
#ifndef IOS
        brls::Box* container = new brls::Box();
        container->setJustifyContent(brls::JustifyContent::CENTER);
        container->setAlignItems(brls::AlignItems::CENTER);
        brls::Label* hint = new brls::Label();
        hint->setFocusable(true);
        hint->setHideHighlight(true);
        hint->setFontSize(32);
        hint->setText("wiliwili/dialog/quit_hint"_i18n);
        container->addView(hint);
        container->setBackgroundColor(brls::Application::getTheme().getColor("brls/background"));
        brls::Application::pushActivity(new brls::Activity(container), brls::TransitionAnimation::NONE);
        brls::Application::getPlatform()->exitToHomeMode(!restart);
        brls::Application::quit();
#endif /* IOS */
    });
    dialog->setCancelable(false);
    dialog->open();
#endif /* TVOS */
}