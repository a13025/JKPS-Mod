#include "../Headers/UiText.hpp"

#include <algorithm>
#include <cctype>
#include <map>


namespace UiText
{
namespace
{
    bool cjkFontAvailable = false;

    bool isNumbered(const std::string &str, std::string &rest)
    {
        auto i = 0ul;
        while (i < str.size() && std::isdigit(static_cast<unsigned char>(str[i])))
            ++i;
        if (i == 0ul || i + 2ul > str.size() || str.compare(i, 2ul, ". ") != 0)
            return false;
        rest = str.substr(i + 2ul);
        return true;
    }

    const std::map<std::string, std::string> &translations()
    {
        static const std::map<std::string, std::string> map
        {
            // Collections
            {"[Statistics text]", "[统计文字]"},
            {"[Statistics text advanced settings]", "[统计文字 · 高级设置]"},
            {"[Statistics text strings]", "[统计文字 · 自定义文本]"},
            {"[Buttons text]", "[按钮文字]"},
            {"[Buttons text advanced settings]", "[按钮文字 · 高级设置]"},
            {"[Button graphics]", "[按钮图形]"},
            {"[Button graphics advanced settings]", "[按钮图形 · 高级设置]"},
            {"[Common parameters]", "[通用参数]"},
            {"[Light animation]", "[点亮动画]"},
            {"[Press animation]", "[按下动画]"},
            {"[Main window]", "[主窗口]"},
            {"[Extra KPS window]", "[附加 KPS 窗口]"},
            {"[Key press visualization]", "[按键可视化]"},
            {"[Key press visualization advanced settings]", "[按键可视化 · 高级设置]"},
            {"[Other]", "[其他]"},
            {"[Statistics save]", "[统计数据保存]"},
            {"[Hotkeys]", "[快捷键]"},

            // Statistics text
            {"Distance between lines", "行间距"},
            {"Text position offset", "文字位置偏移"},
            {"Value position offset", "数值位置偏移"},
            {"Fixed position on value variation", "数值变化时位置固定"},
            {"Font filepath", "字体文件路径"},
            {"Text color", "文字颜色"},
            {"Character size", "字号"},
            {"Outline thickness", "描边粗细"},
            {"Outline color", "描边颜色"},
            {"Bold", "粗体"},
            {"Italic", "斜体"},
            {"Enabled", "启用"},
            {"Show KPS", "显示 KPS"},
            {"Show Max KPS", "显示最大 KPS"},
            {"Show total", "显示总计"},
            {"Show BPM", "显示 BPM"},
            {"Enable advanced mode for statistics text", "启用统计文字高级模式"},
            {"text position offset", "文字位置偏移"},
            {"value position offset", "数值位置偏移"},
            {"fixed position on value variation", "数值变化时位置固定"},
            {"text color", "文字颜色"},
            {"text character size", "文字字号"},
            {"bold", "粗体"},
            {"italic", "斜体"},
            {"text", "文字"},
            {"KPS text when 0", "KPS 为 0 时的文字"},
            {"Total text", "总计文字"},
            {"BPM text", "BPM 文字"},

            // Buttons text
            {"Position offset", "位置偏移"},
            {"Text bounds toggle", "文字边界开关"},
            {"Text bounds", "文字边界"},
            {"Ignore button movement", "忽略按钮移动"},
            {"Show key labels", "显示按键名称"},
            {"Visual keys text position offset", "显示按键文字位置偏移"},
            {"Show key counters", "显示按键计数"},
            {"Key counters text position offset", "按键计数文字位置偏移"},
            {"Show key KPS", "显示按键 KPS"},
            {"Show key BPM", "显示按键 BPM"},
            {"Enable advanced mode for separate button value positions", "启用按钮数值位置独立高级模式"},
            {"Visual key text position offset", "显示按键文字位置偏移"},
            {"Key counter text position offset", "按键计数文字位置偏移"},
            {"Enable advanced mode for button text", "启用按钮文字高级模式"},

            // Button graphics
            {"Distance between buttons", "按钮间距"},
            {"Texture filepath", "贴图文件路径"},
            {"Texture size", "贴图尺寸"},
            {"Size", "尺寸"},
            {"Texture color", "贴图颜色"},
            {"Color", "颜色"},
            {"Enable advanced mode for button graphics", "启用按钮图形高级模式"},

            // Animations
            {"Animation duration (frames)", "动画时长（帧）"},
            {"Scale on click (%)", "点击时缩放 (%)"},
            {"Offset", "偏移"},

            // Background and main window
            {"Background texture filepath", "背景贴图文件路径"},
            {"Background color", "背景颜色"},
            {"Scale background texture if it does not fit", "贴图不匹配时缩放"},
            {"Title bar", "标题栏"},
            {"Render update frequency", "渲染刷新频率"},
            {"Bonus size top", "上方额外尺寸"},
            {"Bonus size bottom", "下方额外尺寸"},
            {"Bonus size left", "左侧额外尺寸"},
            {"Bonus size right", "右侧额外尺寸"},

            // Extra KPS window
            {"Enable from start", "启动时开启"},
            {"Window size", "窗口尺寸"},
            {"Text character size:", "文字字号"},
            {"Number character size", "数字字号"},
            {"Number color", "数字颜色"},
            {"Text font filepath", "文字字体路径"},
            {"Number font filepaht", "数字字体路径"},
            {"Top padding", "顶部内边距"},
            {"Distance between text", "文字间距"},

            // Key press visualization
            {"Speed", "速度"},
            {"Movement rotation", "移动旋转"},
            {"Spawn position offset", "生成位置偏移"},
            {"Fade out distance", "淡出距离"},
            {"Bonus width scale (%)", "额外宽度缩放 (%)"},
            {"Fixed height to replace holds", "长按固定高度"},
            {"Enable advanced mode for key press visualization", "启用按键可视化高级模式"},
            {"Fade line length", "淡出长度"},
            {"Rotation", "旋转"},
            {"Bonus width scale", "额外宽度缩放"},

            // Other
            {"Update statistics on quit", "退出时保存统计"},
            {"Show opposite key values on alt press", "按住 Alt 显示反向数值"},
            {"Value to multiply on click", "点击时数值倍率"},

            // Saved statistics
            {"Saved max KPS", "已保存最大 KPS"},
            {"Saved total", "已保存总计"},

            // Information tab
            {"Hint: Increase window size in \"Main window\" to see effect of this feature!", 
                "提示：调大「主窗口」中的窗口尺寸才能看到此功能的效果！"},
            {"                            Quick Guide", "                            快速指南"},
            {"Click with right mouse button on the key to edit it, then a menu", 
                "用鼠标右键点击按键即可编辑，随后会弹出一个菜单。"},
            {"will pop out. It has 2 fields. First one means the logical key,", 
                "菜单中有两个输入框：第一个是逻辑按键（实际按下的键），"},
            {"the second one is the visual one - how the key will be displayed.", 
                "第二个是显示按键，即该键在界面上显示成什么。"},
            {"Ctrl + \"+/-\" - Add/remove keyboard keys", "Ctrl + \"+/-\" - 添加/移除键盘按键"},
            {"Ctrl + \"</>\" - Add/remove mouse buttons", "Ctrl + \"</>\" - 添加/移除鼠标按键"},
            {"Ctrl + W - Close the program", "Ctrl + W - 关闭程序"},
            {"Ctrl + X - Reset all the statistics", "Ctrl + X - 重置所有统计"},
            {"Ctrl + A - Open graphical menu", "Ctrl + A - 打开图形菜单"},
            {"Ctrl + K - Open KPS extra window", "Ctrl + K - 打开 KPS 附加窗口"},
            {"Alt (hold) - Show opposite buttons values", "按住 Alt - 显示按钮的反向数值"},
        };

        return map;
    }

    const std::string *lookup(const std::string &english)
    {
        const auto &map = translations();
        const auto found = map.find(english);
        return found == map.end() ? nullptr : &found->second;
    }
}

namespace
{
    bool resolveSimple(const std::string &english, std::string &out)
    {
        if (const auto *found = lookup(english))
        {
            out = *found;
            return true;
        }

        struct Prefix
        {
            const char *english;
            const char *chinese;
            std::size_t length;
        };
        static const Prefix prefixes[] 
        {
            {"KPS ", "KPS", 4ul},
            {"Total ", "总计", 6ul},
            {"BPM ", "BPM", 4ul},
        };
        for (const auto &prefix : prefixes)
        {
            if (english.compare(0ul, prefix.length, prefix.english) != 0)
                continue;
            if (const auto *foundRest = lookup(english.substr(prefix.length)))
            {
                out = std::string(prefix.chinese) + " " + *foundRest;
                return true;
            }
        }

        return false;
    }
}

std::string tr(const std::string &english)
{
    if (!cjkFontAvailable)
        return english;

    std::string translated;
    if (resolveSimple(english, translated))
        return translated;

    std::string rest;
    if (isNumbered(english, rest) && resolveSimple(rest, translated))
        return english.substr(0ul, english.size() - rest.size()) + translated;

    if (english.compare(0ul, 12ul, "Saved total ") == 0)
    {
        const auto number = english.substr(12ul);
        if (!number.empty() && std::all_of(number.begin(), number.end(), 
            [] (char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; }))
            return "已保存总计 " + number;
    }

    return english;
}

const char *pick(const char *english, const char *chinese)
{
    return cjkFontAvailable ? chinese : english;
}

sf::String sf(const std::string &utf8)
{
    return sf::String::fromUtf8(utf8.begin(), utf8.end());
}

void setCjkAvailable(bool available)
{
    cjkFontAvailable = available;
}

bool cjkAvailable()
{
    return cjkFontAvailable;
}
}
