#pragma once
#include "AcademyCourse.h"

// Hosted inside the studio panel. Lesson controls only touch the audition transport.
class AcademyLibrary final : public juce::Component
{
public:
    std::function<void()> languageChanged;
    bool usesRussian() const { return russian; }
    std::function<void(int)> openPractice;
    explicit AcademyLibrary (AcademyPlayer& transport, juce::AudioProcessorValueTreeState* params = nullptr) : player (transport)
    {
        juce::PropertiesFile::Options options;
        options.applicationName = "MASTER SPACE 2.0 ACADEMY";
        options.filenameSuffix = "settings";
        options.osxLibrarySubFolder = "Application Support";
        prefs = std::make_unique<juce::PropertiesFile> (options);
        russian = prefs->getBoolValue ("russian", true);
        complete = prefs->getBoolValue ("predelayComplete", false);
        for (auto* button : { &language, &play, &stop, &dry, &shortTime, &longTime, &quiz, &timingTab, &layersTab })
            addAndMakeVisible (*button);
        if (params)
        {
            workbook = std::make_unique<AcademyWorkbook> (*params, *prefs, player);
            workbook->setLanguage (russian);
            workbook->onPractice = [this](int page) { if (openPractice) openPractice (page); };
            addChildComponent (*workbook);
            addAndMakeVisible (courseTab);
            courseTab.onClick = [this] { player.stop(); workbook->setVisible (true); refresh(); };
        }
        timingTab.onClick = [this] { selectLesson (false); };
        layersTab.onClick = [this] { selectLesson (true); };
        selectLesson (false);
        addAndMakeVisible (slider);
        slider.setRange (0, 80, 1);
        slider.setTextValueSuffix (" ms");
        slider.setValue (player.delayMs.load(), juce::dontSendNotification);
        slider.onValueChange = [this] { player.delayMs = int (slider.getValue()); repaint(); };
        language.onClick = [this] { russian = !russian; if (workbook) workbook->setLanguage (russian); prefs->setValue ("russian", russian); refresh(); if (languageChanged) languageChanged(); };
        play.onClick = [this] { player.play(); };
        stop.onClick = [this] { player.stop(); };
        dry.onClick = [this] { if (layers) player.layer = AcademyPlayer::room; else player.dryOnly = !player.dryOnly.load(); refresh(); };
        shortTime.onClick = [this] { choose (5); };
        longTime.onClick = [this] { choose (45); };
        quiz.onClick = [this]
        {
            player.stop();
            blind = !blind; feedback = 0; player.dryOnly = false;
            const int value = blind && juce::Random::getSystemRandom().nextBool() ? 45 : 5;
            if (layers) player.layer = !blind ? AcademyPlayer::room : value == 5 ? AcademyPlayer::early : AcademyPlayer::late;
            else slider.setValue (value, juce::sendNotificationSync);
            refresh();
        };
        setSize (1028, 424);
        refresh();
    }

    void resized() override
    {
        const int x = getWidth() / 2 + 24, w = getWidth() - x - 24;
        courseTab.setBounds (600,10,185,33);
        if (workbook) workbook->setBounds (0,54,getWidth(),getHeight()-54);
        timingTab.setBounds (210, 10, 178, 33); layersTab.setBounds (394, 10, 200, 33);
        language.setBounds (getWidth()-112, 14, 92, 26);
        slider.setBounds (x, 181, w, 34);
        shortTime.setBounds (x, 229, w/3-5, 32); longTime.setBounds (x+w/3, 229, w/3-5, 32);
        dry.setBounds (x+2*w/3, 229, w/3, 32);
        quiz.setBounds (x, 273, w, 32);
        play.setBounds (x, getHeight()-62, w*2/3-4, 38); stop.setBounds (x+w*2/3, getHeight()-62, w/3, 38);
    }
    void paint (juce::Graphics& g) override
    {
        const int mid = getWidth()/2, x = mid+24, w = getWidth()-x-24;
        const juce::Colour ink (0xffe6edf3), blue (0xff74c9ea), gold (0xffdeb674);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff1b3040), 0, 0, juce::Colour (0xff111822), float(getWidth()), float(getHeight()), false));
        g.fillRoundedRectangle (getLocalBounds().toFloat(), 12);
        auto label = [&] (juce::String text, int px, int py, int width, int height, float font, juce::Colour colour, int lines=1) {
            g.setColour (colour); g.setFont (font); g.drawFittedText (text, px, py, width, height, juce::Justification::centredLeft, lines);
        };
        label ("SPACE ACADEMY", 24, 12, 260, 28, 16, gold);
        g.setColour (ink.withAlpha (.16f)); g.drawHorizontalLine (50, 20, float(getWidth()-20));
        if (workbook && workbook->isVisible()) return;
        g.drawVerticalLine (mid, 70, float(getHeight()-25));
        label (tr ("Как услышать комнату", "Hearing the room"), 24, 66, mid-48, 38, 29, ink);
        label (tr ("Сначала удар. Затем отражения от стен. В конце остаётся хвост.", "First the hit, then reflections from the walls. Listen for the tail as the room dies away."), 24, 108, mid-48, 56, 17, ink, 3);
        const float start = 45.f, right = float(mid-35), base = 301.f;
        const float first = start + 40.f + (blind ? 50.f : 1.45f*float(player.delayMs.load()));
        g.setColour (ink.withAlpha (.16f)); g.drawLine (start, base, right, base);
        g.setColour (blue); g.drawLine (start+8, base, start+8, base-88, 3);
        const bool reveal = !blind && !player.dryOnly;
        if (reveal) {
            g.setColour (gold);
            if (player.layer != AcademyPlayer::late) for (int i=0;i<6;++i) g.drawLine (first+i*8, base, first+i*8, base-67+i*8, 2);
            juce::Path tail; tail.startNewSubPath (first+50, base);
            for (int i=0;i<=100;++i) {
                const float t=float(i)/100;
                tail.lineTo (first+50+(right-first-50)*t, base-36*std::exp(-3*t)*std::abs(std::sin(i*1.31f)));
            }
            tail.lineTo (right,base); tail.closeSubPath(); g.setColour (gold.withAlpha (.55f)); if (player.layer != AcademyPlayer::early) g.fillPath (tail);
        }
        label (tr ("Атака", "Attack"), 30, 310, 96, 25, 15, blue);
        if (reveal) label (player.layer == AcademyPlayer::early ? tr ("Ранние отражения", "Early reflections") : player.layer == AcademyPlayer::late ? tr ("Поздний хвост", "Late tail") : tr ("Отражения → хвост", "Reflections → tail"), int(first), 310, mid-int(first)-14, 25, 15, gold);
        label (tr ("Схема первого удара", "First hit · schematic"), 24, 365, mid-48, 24, 14, ink.withAlpha(.65f));
        label (layers ? tr ("Из чего состоит комната?", "What makes a room?") : tr ("Малый барабан  /  PRE-DELAY", "Snare drum  /  PRE-DELAY"), x, 66, w, 38, 24, ink);
        label (layers ? (blind ? tr ("Какой слой звучит с ударом: первые отражения или хвост?", "Which layer accompanies the hit: early reflections or late tail?") : tr ("Включите звук. Сравните первые отражения и хвост. Где слышны границы стен, а где пространство продолжается после удара?", "Start playback. Compare early reflections and the late tail. Which suggests the walls, and which fills the silence after the hit?")) : blind ? tr ("Послушайте и выберите задержку на слух.", "Listen and identify the delay by ear.")
                     : tr ("Сравните 5 и 45 мс. При каком значении удар яснее отделяется от комнаты? Затем найдите границу сами.", "Compare 5 and 45 ms. When does the hit stand apart from the room? Move the slider to find the boundary."), x, 107, w, 67, 17, ink, 3);
        auto status = feedback == 1 ? tr ("Верно. Урок пройден.", "Correct. Lesson complete.")
                    : feedback == 2 ? tr ("Послушайте ещё раз.", "Listen again and retry.")
                    : complete ? tr ("Урок пройден", "Lesson complete") : juce::String();
        label (status,x,314,w,30,16,gold);
    }
private:
    AcademyPlayer& player;
    std::unique_ptr<juce::PropertiesFile> prefs;
    juce::TextButton language, play, stop, dry, shortTime { "5 ms" }, longTime { "45 ms" }, quiz;
    juce::TextButton timingTab, layersTab;
    juce::TextButton courseTab;
    std::unique_ptr<AcademyWorkbook> workbook;
    juce::Slider slider;
    bool layers = false;
    void selectLesson (bool next)
    {
        if (workbook) workbook->setVisible (false);
        layers = next; blind = false; feedback = 0; player.stop(); player.dryOnly = false; player.layer = AcademyPlayer::room;
        complete = prefs->getBoolValue (layers ? "layersComplete" : "predelayComplete", false);
        refresh();
    }
    bool russian = true, complete = false, blind = false;
    int feedback = 0;
    juce::String tr (const char* ru, const char* en) const { return juce::String::fromUTF8 (russian ? ru : en); }
    void choose (int value)
    {
        if (!blind && layers) player.layer = value == 5 ? AcademyPlayer::early : AcademyPlayer::late;
        else if (!blind) { player.dryOnly = false; slider.setValue (value, juce::sendNotificationSync); }
        else if (layers ? player.layer == (value == 5 ? AcademyPlayer::early : AcademyPlayer::late) : player.delayMs == value) { feedback = 1; complete = true; prefs->setValue (layers ? "layersComplete" : "predelayComplete", true); }
        else feedback = 2;
        refresh();
    }
    void refresh()
    {
        const bool reading = workbook && workbook->isVisible();
        courseTab.setButtonText (tr ("Курс по ручкам", "Control workshop"));
        courseTab.setToggleState (reading, juce::dontSendNotification);
        for (auto* b : { &shortTime, &longTime, &dry, &quiz, &play, &stop }) b->setVisible (!reading);
        timingTab.setButtonText (tr ("Атака и задержка", "Attack and delay"));
        layersTab.setButtonText (tr ("Отражения и хвост", "Reflections and tail"));
        timingTab.setToggleState (!reading && !layers, juce::dontSendNotification);
        layersTab.setToggleState (!reading && layers, juce::dontSendNotification);
        shortTime.setButtonText (layers ? tr ("Ранние", "Early") : "5 ms");
        longTime.setButtonText (layers ? tr ("Хвост", "Late") : "45 ms");
        shortTime.setToggleState (layers && !blind && player.layer == AcademyPlayer::early, juce::dontSendNotification);
        longTime.setToggleState (layers && !blind && player.layer == AcademyPlayer::late, juce::dontSendNotification);
        dry.setToggleState (layers && !blind && player.layer == AcademyPlayer::room, juce::dontSendNotification);
        language.setButtonText (russian ? "English" : juce::String::fromUTF8 ("Русский"));
        play.setButtonText (tr ("Слушать через выход плагина", "Play through plug-in output"));
        stop.setButtonText (tr ("Стоп", "Stop"));
        dry.setButtonText (layers ? tr ("Вместе", "Together") : player.dryOnly ? tr ("Сухой звук", "Dry only") : tr ("С отражениями", "With reflections"));
        quiz.setButtonText (blind ? tr ("Вернуться к уроку", "Back to lesson") : tr ("Проверить на слух", "Ear test"));
        slider.setVisible (!reading && !blind && !layers); dry.setEnabled (!blind); repaint();
    }
};
