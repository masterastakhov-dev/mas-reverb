#pragma once
#include "AcademyLibrary.h"
#include "StudioLook.h"
#include "AcademyRooms.h"

class AcademyLesson final : public juce::Component, private juce::Timer
{
public:
    std::function<void()> languageChanged;
    std::function<void(int)> openPractice;
    bool usesRussian() const { return ru; }

    explicit AcademyLesson (AcademyPlayer& transport, juce::AudioProcessorValueTreeState* params = nullptr, juce::File testSettings = {})
        : player (transport), library (transport,params)
    {
        juce::PropertiesFile::Options opts;
        opts.applicationName="MASTER SPACE VISUAL ACADEMY"; opts.filenameSuffix="settings"; opts.osxLibrarySubFolder="Application Support";
        prefs=testSettings==juce::File() ? std::make_unique<juce::PropertiesFile>(opts) : std::make_unique<juce::PropertiesFile>(testSettings,opts);
        ru=prefs->getBoolValue("russian",true); last=juce::jlimit(1,5,prefs->getIntValue("bookPage",1));
        visited=prefs->getIntValue("visited",0);
        bookmark=juce::jlimit(1,8,prefs->getIntValue("bookRoute",last));
        section=juce::jlimit(0,8,prefs->getIntValue("deepSection",0));
        method=juce::jlimit(0,4,prefs->getIntValue("methodStep",0));
        pro=prefs->getBoolValue("deepPro",false);
        atlas=juce::ImageCache::getFromMemory(AcademyRooms::academy_rooms_jpg,AcademyRooms::academy_rooms_jpgSize);
        for (auto* b : {&home,&language,&prev,&next,&listen,&deep,&resume,&level,&choice[0],&choice[1],&choice[2]}) addChildComponent(*b);
        for (int i=0;i<7;++i) {
            addChildComponent(cards[i]);
            cards[i].onClick=[this,i] { if(i==0) go(1); else if(i==1 || i==6) go(8); else if(i==4) {method=0; go(7); } };
        }
        home.onClick=[this]{go(0);}; resume.onClick=[this]{go(bookmark);};
        language.onClick=[this]{ru=!ru; prefs->setValue("russian",ru); refresh(); if(languageChanged)languageChanged();};
        prev.onClick=[this]{turn(-1);}; next.onClick=[this]{turn(1);};
        deep.onClick=[this]{if(page==6) go(last); else {section=0; prefs->setValue("deepSection",0);go(6);}};
        level.onClick=[this]{pro=!pro; prefs->setValue("deepPro",pro);refresh();};
        listen.onClick=[this]{if(audition){player.stop();audition=false;}else if(player.available()){player.playBook();audition=true;}refresh();};
        for(int i=0;i<3;++i) choice[i].onClick=[this,i]{knob.setValue(picks()[i],juce::sendNotificationSync);};
        knob.getProperties().set("studioKnob","medium"); knob.setTextBoxStyle(juce::Slider::TextBoxBelow,false,95,20);
        knob.onValueChange=[this]{values[lesson()]=knob.getValue(); player.bookValue=float(knob.getValue()); repaint();};
        addChildComponent(knob); addChildComponent(library);
        library.openPractice=[this](int p){if(openPractice)openPractice(p);};
        setSize(1028,424); go(0);
    }
    void visibilityChanged() override { if(!isShowing()){player.stop();audition=false;} }
    void go(int target)
    {
        if(target!=6 && page!=6) {player.stop();audition=false;}
        if(target==0 || target>=7){player.stop();audition=false;}
        page=target; if(page>=1 && page<=5){last=page; visited|=1<<(page-1); prefs->setValue("bookPage",last); prefs->setValue("visited",visited);}
        if(page!=0) {bookmark=page;prefs->setValue("bookRoute",page); }
        if(page==8) {
            for(auto* c:library.getChildren()) if(auto* b=dynamic_cast<juce::TextButton*>(c))
                if(b->getButtonText()=="Control workshop" || b->getButtonText()==u("Курс по ручкам")) b->triggerClick();
        }
        if(page>=1 && page<=6){
            int k=lesson(); knob.setRange(lo[k],hi[k],k==4?.1:1);
            knob.setTextValueSuffix(units[k]); knob.setValue(values[k],juce::dontSendNotification);
            player.bookLesson=k; player.bookValue=float(values[k]);
        }
        animation=1;refresh(); startTimerHz(24);
    }
    void resized() override
    {
        home.setBounds(24,12,126,25); language.setBounds(938,12,66,25);
        resume.setBounds(42,337,235,37);
        cards[0].setBounds(24,60,452,323);
        for(int i=1;i<7;++i) cards[i].setBounds(489+(i-1)%2*261,60+(i-1)/2*109,253,101);
        prev.setBounds(837,380,72,30);next.setBounds(917,380,87,30);
        deep.setBounds(600,331,179,30);listen.setBounds(790,331,123,30);
        knob.setBounds(908,145,98,118);
        for(int i=0;i<3;++i)choice[i].setBounds(600+i*99,286,92,28);
        level.setBounds(813,50,189,25);
        library.setBounds(0,44,1028,380);
        if(page==6){knob.setBounds(908,127,98,118); for(int i=0;i<3;++i)choice[i].setBounds(600+i*99,270,92,25);}
    }
    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff10151b));
        line(g, page==0?"MASTER SPACE":title(page),page==0?25:165,10,720,28,17,gold(),true);
        g.setColour(gold().withAlpha(.35f));g.drawHorizontalLine(46,24,1004);
        if(page==0){paintCover(g);return;} if(page==8)return;
        if(page==7){paintMethod(g);footer(g,method+1,5);return;}
        const int k=lesson();
        scene(g,k,{24,58,553,245});
        paintPaths(g,k);
        paintDiagram(g,k);
        if(page==6){paintDeep(g);}
        else {
            line(g,tr("ОСНОВЫ ПРОСТРАНСТВА","FUNDAMENTALS"),600,65,385,20,12,gold(),true);
            line(g,names[k],600,87,398,49,32,white(),true);
            line(g,tr(blurbRu[k],blurbEn[k]),600,139,292,77,18,white());
            line(g,tr(listenRu[k],listenEn[k]),600,217,292,55,14,muted());
        }
        footer(g,last,5);
    }
private:
    static juce::String u(const char* x){return juce::String::fromUTF8(x);}
    juce::String tr(const char* a,const char* b)const{return u(ru?a:b);}
    static juce::Colour gold(){return juce::Colour(0xffe6ba7c);}
    static juce::Colour white(){return juce::Colour(0xfff3ece0);}
    static juce::Colour muted(){return juce::Colour(0xffb6c4cd);}
    static void line(juce::Graphics& g,juce::String s,int x,int y,int w,int h,float size,juce::Colour col,bool bold=false)
    {
        g.setColour(col);g.setFont(juce::Font(juce::FontOptions(size,bold?juce::Font::bold:juce::Font::plain)));
        g.drawFittedText(s,x,y,w,h,juce::Justification::centredLeft,juce::jmax(1,int(h/(size*1.03f))),0.92f);
    }
    void scene(juce::Graphics& g,int tile,juce::Rectangle<int> r)
    {
        juce::Graphics::ScopedSaveState clip(g); g.reduceClipRegion(r);
        auto img=atlas.getClippedImage({(tile%2)*atlas.getWidth()/2+2,tile/2*atlas.getHeight()/3+2,atlas.getWidth()/2-4,atlas.getHeight()/3-4});
        g.setColour(juce::Colours::white);g.drawImage(img,r.toFloat(),juce::RectanglePlacement::fillDestination);
    }
    void shade(juce::Graphics& g,juce::Rectangle<int> r,float amount){
        g.setGradientFill(juce::ColourGradient(juce::Colours::transparentBlack,0,float(r.getY()),juce::Colours::black.withAlpha(amount),0,float(r.getBottom()),false));g.fillRect(r);
    }
    juce::String title(int n)const{
        if(n==6)return tr("ПОДРОБНЕЕ   /   PRE-DELAY","DEEP KNOWLEDGE   /   PRE-DELAY");
        if(n==7)return "ASTAKHOV METHOD";if(n==8)return tr("БИБЛИОТЕКА","LIBRARY");return "SPACE ACADEMY";
    }
    int lesson()const{return juce::jlimit(0,4,last-1);}
    const double* picks()const{return comparisons[lesson()];}
    void paintCover(juce::Graphics& g){
        auto r=cards[0].getBounds();scene(g,2,r);shade(g,r,.93f);
        line(g,"INTERACTIVE BOOK OF SOUND",42,195,408,20,13,gold(),true);
        line(g,"Space Academy",39,214,425,65,48,white(),true);
        line(g,"DON'T ADD REVERB. CREATE SPACE.",42,281,412,27,17,white());
        const int tiles[]={0,0,3,1,5,4,2};
        for(int i=1;i<7;++i){r=cards[i].getBounds();scene(g,tiles[i],r);shade(g,r,.96f);
            line(g,sections[i],r.getX()+12,r.getBottom()-43,228,24,16,white(),true);
            const bool preview=i==2||i==3||i==5;
            line(g,preview?tr("В следующих главах","Upcoming chapter"):tr(captionsRu[i],captionsEn[i]),r.getX()+12,r.getBottom()-21,226,16,12,gold());}
        line(g,tr("Основы пространства","Fundamentals"),24,385,410,25,15,muted());
    }
    void paintPaths(juce::Graphics& g,int k){
        const float t=audition?player.bookTime.load():0.f;
        const float delay=k==3?float(values[k])*.001f:.005f;
        const float amp=audition?juce::jlimit(0.f,1.f,1.f-(t-.02f)*3.f):.35f;
        const float reflected=audition?(t<delay+.02f?0.f:std::exp(-(t-delay-.02f)*(k==4?6.9f/float(values[k]):4.f))):.4f;
        const float sourceX=k==2?140+float(values[k])*1.75f:121.f;
        juce::Path direct;direct.startNewSubPath(sourceX,225);direct.lineTo(480,222);
        studio::glowStroke(g,direct,juce::Colour(0xff74cfee),1.2f,3.8f,amp*.8f);
        if(k!=0){for(int i=0;i<3;++i){juce::Path bounce;bounce.startNewSubPath(sourceX,225);bounce.lineTo(260.f+45*i,100.f+18*i);bounce.lineTo(480,222);
            float energy=k==1?juce::Decibels::decibelsToGain(float(values[k])):1;
            studio::glowStroke(g,bounce,gold(),1,3,juce::jlimit(0.f,.85f,reflected*energy/(1+i*.36f)));}}
    }
    void paintDiagram(juce::Graphics& g,int k){
        const float v=float(values[k]); const int x=38,y=340;
        line(g,tr("СХЕМА","ILLUSTRATION"),37,307,115,19,10,gold(),true);
        juce::Path p;g.setColour(juce::Colour(0xff69c8ee));g.drawLine(x,y+21,x,y+21-(k==0?32.f*juce::Decibels::decibelsToGain(v):30.f),3);
        float start=x+28+(k==3?juce::jmin(395.f,v*.85f):15);
        const float end=546;g.setColour(gold());
        if(k!=0){for(int i=0;i<7;++i){float a=start+i*5;float height=(k==1?juce::jlimit(1.f,26.f,(v+60)*.40f):24.f)/(1.f+i*.24f);
            g.drawLine(a,y+21,a,y+21-height,2);}
            if(k!=1){p.startNewSubPath(start+36,y+21);
                for(int i=0;i<=180;++i){float t=i/180.f;p.lineTo(start+36+(end-start-36)*t,y+21-23*std::exp(-t*(k==4?8.f/(v+.35f):3.f))*std::abs(std::sin(i*.67f)));}
                p.lineTo(end,y+21);p.closeSubPath();g.setColour(gold().withAlpha(.68f));g.fillPath(p);}
        }
        if(k==2){float q=50+v*4.8f;g.setColour(juce::Colour(0xff69c8ee));g.fillEllipse(q,316,7,7);}
        line(g,k==0?tr("Прямая атака","Direct attack"):k==3?tr("Прямой звук  →  задержка  →  отражения и хвост","Direct  →  pre-delay  →  reflections and tail"):tr("Атака и отражённая энергия","Attack and reflected energy"),140,305,425,23,13,muted());
        if(k==3 && audition){float phase=player.bookTime.load();if(phase>v*.001f && phase<v*.001f+.25f){
            g.setColour(gold().withAlpha(.45f));g.drawRect(24,58,553,245,2);}}
    }
    void footer(juce::Graphics& g,int pos,int count){
        g.setColour(white().withAlpha(.14f));g.drawHorizontalLine(372,24,1004);
        line(g,juce::String(pos)+"  /  "+juce::String(count),25,380,72,30,16,gold(),true);
        for(int i=0;i<count;++i){g.setColour((page==7?i<pos:(visited & (1<<i))!=0)?gold():juce::Colour(0xff374451));g.fillRoundedRectangle(102+i*32.f,394,26,3,1);}
    }
    void turn(int dir){if(page==6){section=juce::jlimit(0,8,section+dir);prefs->setValue("deepSection",section);refresh();}else if(page==7){method=juce::jlimit(0,4,method+dir);prefs->setValue("methodStep",method);refresh();}else go(juce::jlimit(0,5,page+dir));}
    void refresh();
    void paintMethod(juce::Graphics&);
    void paintDeep(juce::Graphics&);
    void timerCallback()override{animation-=.12f;if(animation<=0 && !(audition && isShowing()))stopTimer();repaint();}
    void paintOverChildren(juce::Graphics& g)override{if(animation>0){g.setColour(juce::Colour(0xff10151b).withAlpha(animation*.38f));g.fillAll();}}
    AcademyPlayer& player;
    AcademyLibrary library;
    studio::Knob knob;
    std::unique_ptr<juce::PropertiesFile> prefs;
    juce::Image atlas;
    juce::TextButton home,language,prev,next,listen,deep,resume,level,choice[3],cards[7];
    int page=0,last=1,bookmark=1,method=0,section=0,visited=0;
    bool ru=true,pro=false,audition=false;
    float animation=0;
    double values[5]={-6,-6,35,45,1.8};
    inline static constexpr double lo[]={-36,-60,0,0,.1},hi[]={0,12,100,500,30};
    inline static constexpr double comparisons[][3]={{-18,-9,0},{-24,-9,0},{10,45,85},{5,45,120},{.5,1.8,4}};
    inline static constexpr const char* units[]={" dB"," dB"," %"," ms"," s"};
    inline static constexpr const char* names[]={"Direct Sound","Early Reflections","Depth","Pre-Delay","Decay"};
    inline static constexpr const char* sections[]={"FUNDAMENTALS","COMPLETE CONTROL COURSE","INSTRUMENT ACADEMY","SPACE LAB","ASTAKHOV METHOD","CHALLENGES","LIBRARY"};
    inline static constexpr const char* captionsRu[]={"","98 упражнений","","","Пять шагов","", "Все сравнения A/B"};
    inline static constexpr const char* captionsEn[]={"","98 exercises","","","Five steps","", "All A/B comparisons"};
    inline static constexpr const char* blurbRu[]={"Удар первым доходит до слушателя по прямому пути. Начните с его сухой атаки.","Первые отражения приходят со стен короткими группами. Прибавьте EARLY и прислушайтесь к границам комнаты.","Переместите источник от переднего плана к заднему. Слушайте соотношение атаки и отражений.","Отделите атаку от начала отражённого звука. Стены комнаты остаются на своих местах.","Удлините затухание. После одного удара послушайте, как долго энергия остаётся в комнате."};
    inline static constexpr const char* blurbEn[]={"The direct path delivers the first attack. Start with the dry hit.","Early returns arrive in clusters. Raise EARLY and listen for the boundaries of the room.","Move the source from front to back. Follow the balance between attack and reflections.","Separate the attack from the onset of the wet sound. The walls stay in place.","Lengthen the decay. After one hit, listen to how long the room holds its energy."};
    inline static constexpr const char* listenRu[]={"Меняйте OUTPUT. Найдите комфортную громкость сухого удара.","Поздний хвост выключен. Слышно ли отдельное эхо?","Сравните 10 и 85 %. Следите за читаемостью атаки.","Сравните 5, 45 и 120 мс на одном ударе.","Сравните 0,5 и 4 секунды на том же источнике."};
    inline static constexpr const char* listenEn[]={"Adjust OUTPUT for a comfortable dry reference.","The late tail is muted. Can you pick out a single echo?","Compare 10 and 85%. Follow the definition of the attack.","Compare 5, 45 and 120 ms on the same hit.","Compare 0.5 and 4 seconds on the same source."};
};

inline void AcademyLesson::refresh()
{
    const bool cover=page==0, article=page>=1 && page<=6, details=page==6;
    for(int i=0;i<7;++i){auto& b=cards[i]; b.setVisible(cover); b.setAlpha(0.f);
        b.setEnabled(i!=2 && i!=3 && i!=5); b.setTitle(sections[i]); b.setTooltip(sections[i]);}
    resume.setVisible(cover);resume.toFront(false);resume.setButtonText(tr("Продолжить обучение","Continue learning"));
    home.setVisible(!cover);home.setButtonText(tr("← Содержание","← Contents"));
    language.setVisible(page!=8);language.setButtonText(ru?"EN":"RU");
    prev.setVisible(!cover && page!=8);next.setVisible(prev.isVisible());
    prev.setButtonText(tr("← Назад","← Back"));next.setButtonText(tr("Далее →","Next →"));
    prev.setEnabled(details?section>0:page==7?method>0:true);
    next.setEnabled(details?section<8:page==7?method<4:page<5);
    listen.setVisible(article);listen.setButtonText(audition?tr("Стоп","Stop"):tr("▶ Слушать","▶ Listen"));
    deep.setVisible(page==4 || details);deep.setButtonText(details?tr("← К уроку","← Lesson"):tr("Подробнее","Deep knowledge"));
    level.setVisible(details);level.setButtonText(pro?"PRO   /   Basic":"BASIC   /   Pro");
    knob.setVisible(article);
    for(int i=0;i<3;++i){choice[i].setVisible(article);choice[i].setButtonText(juce::String(picks()[i],picks()[i]!=int(picks()[i])?1:0)+units[lesson()]);}
    library.setVisible(page==8);if(page==8)library.toFront(false);
    if(audition) startTimerHz(24);
    resized();repaint();
}
inline void AcademyLesson::paintMethod(juce::Graphics& g)
{
    static const char* steps[]={"Dry","Early","Depth","Late","Context"};
    static const char* ruText[]={"Сначала зафиксируйте атаку и тембр сухого источника.","Добавьте ранние отражения и послушайте, где появляются границы помещения.","Разместите источники на трёх планах. Сравните их при близкой воспринимаемой громкости.","Добавьте хвост. Оставьте промежутки между фразами слышимыми.","Верните весь микс. Проверьте, слышны ли атака и пространство в плотном фрагменте."};
    static const char* enText[]={"Establish the attack and timbre of the dry source.","Bring up early reflections and listen for the boundaries of the room.","Place sources on three planes. Compare them at similar perceived levels.","Introduce the tail. Listen through the spaces between phrases.","Bring back the full mix. Check whether both attack and space survive the busiest phrase."};
    scene(g,method==4?5:method==3?4:method,{24,60,576,292});shade(g,{24,60,576,292},.65f);
    line(g,"ASTAKHOV METHOD",46,297,490,40,25,white(),true);
    line(g,tr("ПЯТЬ ШАГОВ","FIVE STEPS"),626,76,375,20,13,gold(),true);
    line(g,steps[method],624,105,374,60,43,white(),true);
    line(g,tr(ruText[method],enText[method]),626,183,365,110,21,white());
}
inline void AcademyLesson::paintDeep(juce::Graphics& g)
{
    static const char* headings[]={"What is it?","How it works","Why","Listen to","Application","Common mistakes","Interaction","Master’s tip","Practice"};
    static const char* titles[]={"Что это?","Как это работает","Зачем","Что слушать","Применение","Типичные ошибки","Взаимодействие","Авторский совет","Практика"};
    static const char* basicRu[]={"Пауза между прямой атакой и подачей сигнала в тракт отражений.","Прямой удар проходит сразу. Сигнал для комнаты поступает позже.","Пауза помогает услышать начало слова или удар палочки.","Прислушайтесь к просвету после щелчка и до отклика комнаты.","На малом сравните 5 и 45 мс. Сохраните тот вариант, в котором атака читается лучше.","Большая пауза может превратить слитный отклик в отдельное эхо.","PRE-DELAY отодвигает начало отражений. DECAY меняет их дальнейшее затухание.","Место для комментария Александра Астахова после согласования.","Сравните три значения. Найдите границу, где комната начинает звучать отдельным событием."};
    static const char* basicEn[]={"The gap between the direct attack and the feed to the wet path.","The dry hit passes immediately. The room receives its input later.","The gap can expose the beginning of a word or a stick attack.","Listen for space between the click and the return from the room.","Try 5 and 45 ms on the snare. Which preserves the attack better?","A long gap can turn a fused return into a separate echo.","PRE-DELAY offsets the start. DECAY changes the subsequent energy loss.","Reserved for an approved note by Alexander Astakhov.","Compare all three settings. Find the point where the room becomes a separate event."};
    static const char* proRu[]={"Задерживается вход wet-тракта. Первый слышимый отклик включает также время пути отражения.","Сравнивайте при фиксированных DEPTH, MIX и уровне EARLY. Геометрия и интервалы между отражениями сохраняются.","Короткий разрыв может снизить маскировку согласной ранней энергией. Проверьте эффект в полном миксе.","Слушайте отдельно начальную атаку, тишину после неё и первый плотный участок отражений.","Проверьте фразу с короткими промежутками. Поздний отклик может попасть на следующий слог.","При MIX 100 % для оценки просвета требуется слышимая сухая дорожка.","Время прихода первых отражений зависит и от геометрии. 45 мс на ручке не описывают размер помещения.","Авторский совет появится после согласования текста с Александром Астаховым.","При одном DECAY найдите границу эха. Повторите с более тихим EARLY и сравните результат."};
    static const char* proEn[]={"The wet input is delayed. Arrival of the first audible return also includes its propagation time.","Hold DEPTH, MIX and EARLY level fixed. Wall geometry and spacing between returns stay constant.","A short gap may reduce early-energy masking of consonants. Check the effect in the full mix.","Separate the attack, the gap and the first dense cluster of returns by ear.","Use a phrase with short gaps. A delayed return may land on the following syllable.","At 100% wet you need an audible dry track to judge the gap.","Early arrival also depends on geometry. A setting of 45 ms does not specify a room size.","An author’s note will appear after Alexander Astakhov approves it.","At fixed DECAY, find the echo threshold. Repeat with a quieter EARLY level."};
    line(g,juce::String(section+1)+" / 9",600,54,170,23,14,gold(),true);
    line(g,tr(titles[section],headings[section]),598,83,398,41,26,white(),true);
    line(g,pro?tr(proRu[section],proEn[section]):tr(basicRu[section],basicEn[section]),600,125,296,125,18,white());
}
