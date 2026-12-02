#pragma once

#include "audio/GuiAudioInterface.hpp"
#include "gui/Gui.hpp"
#include "gui/HeadingLevel.hpp"
#include "gui/Sizers.hpp"
#include "misc/Compatibility.hpp"
#include <TGUI/Backend/SFML-Graphics.hpp>
#include <TGUI/TGUI.hpp>
#include <functional>
#include <string>

// https://github.com/llvm/llvm-project/issues/36032
struct [[nodiscard]] WidgetOptions final
{
    std::optional<std::string> id = std::nullopt;
    bool enabled = true;
    std::optional<std::string> className =
        std::nullopt; ///< Class name is a name of a custom renderer defined in
                      ///< the Theme file
};

// https://github.com/llvm/llvm-project/issues/36032
struct [[nodiscard]] SliderProperties final
{
    std::function<std::string(float)> valueFormatter = [](float val)
    { return std::to_string(val); };
    float low = 0.f;
    float high = 100.f;
    float step = 1.f;
};

class WidgetBuilder final
{
public:
    using Label = std::string;

public:
    template<class T>
    [[nodiscard]] static T::Ptr createContainer(
        const tgui::Layout2d& size,
        const Sizer& sizer,
        const WidgetOptions& options = {})
    {
        auto&& container = T::create(size);
        applyOptionsToWidget(options, container);

        if constexpr (std::is_same<T, tgui::ScrollablePanel>::value)
        {
            container->getRenderer()->setScrollbarWidth(
                sizer.getBaseFontSize());
        }

        return container;
    }

    template<class T>
    [[nodiscard]] static T::Ptr
    createContainer(const Sizer& sizer, const WidgetOptions& options = {})
    {
        return createContainer<T>({ "100%", "100%" }, sizer, options);
    }

    [[nodiscard]] static inline tgui::Label::Ptr createTextLabel(
        const std::string& text, const Sizer& sizer, bool justify = false)
    {
        return createLabelInternal(
            text,
            HeadingLevel::Regular,
            sizer,
            justify ? tgui::HorizontalAlignment::Center
                    : tgui::HorizontalAlignment::Left);
    }

    [[nodiscard]] static inline tgui::Label::Ptr createHeading(
        const std::string& text,
        const Sizer& sizer,
        HeadingLevel level = HeadingLevel::H1,
        tgui::HorizontalAlignment alignment = tgui::HorizontalAlignment::Center)
    {
        return createLabelInternal(text, level, sizer, alignment);
    }

    [[nodiscard]] static tgui::Container::Ptr createRow(const Sizer& sizer);

    // Create button with 100% size of the parent (but default font size)
    [[nodiscard]] static tgui::Button::Ptr createButton(
        const Label& label,
        std::function<void(void)> onClick,
        const Sizer& sizer,
        GuiAudioInterface& audioPlayer,
        const WidgetOptions& options = WidgetOptions {});

    // Create a button that can fit inside an option row
    [[nodiscard]] static tgui::Button::Ptr createRowButton(
        const Label& label,
        std::function<void(void)> onClick,
        const Sizer& sizer,
        GuiAudioInterface& audioPlayer,
        const WidgetOptions& options = WidgetOptions {});

    [[nodiscard]] static tgui::Button::Ptr createTexturedButton(
        const tgui::Texture& texture,
        std::function<void(void)> onClick,
        GuiAudioInterface& audioPlayer,
        const WidgetOptions& options = WidgetOptions {});

    [[nodiscard]] static tgui::CheckBox::Ptr createCheckbox(
        bool checked,
        std::function<void(bool)> onChange,
        const WidgetOptions& options = {});

    [[nodiscard]] static tgui::Container::Ptr createSlider(
        float value,
        std::function<void(float)> onChange,
        Gui& gui,
        const Sizer& sizer,
        const SliderProperties& properties = {},
        const WidgetOptions& options = {});

    [[nodiscard]] static tgui::ComboBox::Ptr createDropdown(
        const std::vector<std::string>& items,
        const std::string& selected,
        std::function<void(std::size_t)> onSelect,
        const Sizer& sizer,
        const WidgetOptions& options = {});

    [[nodiscard]] static tgui::EditBox::Ptr createTextInput(
        const std::string& initialValue,
        std::function<void(tgui::String)> onChange,
        const Sizer& sizer,
        const std::string& regexValidator = "",
        const WidgetOptions& options = {});

    template<std::integral Number>
    [[nodiscard]] static tgui::EditBox::Ptr createNumericInput(
        Number value,
        std::function<void(Number)> onChange,
        const std::string& validator = getUnsignedNumericValidator(),
        const WidgetOptions& options = {})
    {
        return createTextInput(
            std::to_string(value),
            [onChange](const tgui::String& newVal)
            {
                auto converted = std::stoul(newVal.toStdString());
                if (converted > std::numeric_limits<Number>::max())
                    throw std::runtime_error(uni::format(
                        "Number is too big to fit {} bytes", sizeof(Number)));
                onChange(static_cast<Number>(converted));
            },
            validator,
            options);
    }

    [[nodiscard]] static tgui::Tabs::Ptr createTabs(
        const std::vector<Label>& tabLabels,
        std::function<void(const tgui::String&)> onTabChange,
        const Sizer& sizer,
        GuiAudioInterface& audioPlayer,
        const WidgetOptions& options = {});

    [[nodiscard]] static tgui::SeparatorLine::Ptr createSeparator();

    [[nodiscard]] static tgui::Container::Ptr createCarousel(
        const size_t pageCount,
        std::function<void(const tgui::Container::Ptr, size_t)> onPageChange,
        const Sizer& sizer,
        GuiAudioInterface& audioPlayer);

    /**
     *  Mix of dropdown and carousel. You have two buttons as in carousel
     *  to pick between options you would feed to a dropdown.
     */
    [[nodiscard]] static tgui::Container::Ptr createListChoice(
        const std::vector<std::string>& items,
        const size_t selectedIdx,
        std::function<void(std::size_t)> onSelect,
        const Sizer& sizer,
        GuiAudioInterface& player,
        const WidgetOptions& options = {});

    [[nodiscard]] static constexpr std::string
    getUnsignedNumericValidator() noexcept
    {
        return "(0|[1-9][0-9]*)";
    }

    [[nodiscard]] static constexpr std::string
    getPositiveNumericValidator() noexcept
    {
        return "[1-9][0-9]*";
    }

    static void setButtonEnabled(tgui::Button::Ptr button, bool enabled)
    {
        button->setEnabled(enabled);
        button->getRenderer()->setOpacity(enabled ? 1.f : 0.5f);
    }

private:
    [[nodiscard]] static tgui::Label::Ptr createLabelInternal(
        const std::string& text,
        const HeadingLevel& level,
        const Sizer& sizer,
        tgui::HorizontalAlignment alignment);

    static void
    applyOptionsToWidget(WidgetOptions options, tgui::Widget::Ptr widget)
    {
        if (options.id) widget->setWidgetName(options.id.value());
        widget->setEnabled(options.enabled);
        widget->getRenderer()->setOpacity(options.enabled ? 1.f : 0.5f);

        if (options.className)
        {
            widget->setRenderer(
                tgui::Theme::getDefault()->getRenderer(*options.className));
        }
    }

    static void updateDropdownItems(
        tgui::ComboBox::Ptr dropdown, const std::vector<std::string>& items);
};
