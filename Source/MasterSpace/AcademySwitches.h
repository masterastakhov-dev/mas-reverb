#pragma once
namespace academyCourse
{
// The reference recordings correspond to drills only. These pages use the live processor.
inline constexpr Drill switches[] {
    {0,"algo",0,2,"Сравните Studio Room, Chamber и Hall при одинаковом DECAY. Слушайте структуру первых отражений.","Compare Studio Room, Chamber and Hall at the same decay. Follow the early reflection pattern."},
    {0,"locklevel",0,1,"Сравните перемещение DEPTH с фиксацией уровня и без неё.","Compare a DEPTH sweep with the level lock on and off."},
    {0,"locktone",0,1,"Перемещайте DEPTH. Следите за тембром при включённой фиксации.","Move DEPTH and follow the tone with the lock engaged."},
    {0,"lockdecay",0,1,"Перемещайте DEPTH и сравните длительность послезвучия.","Move DEPTH and compare how long the tail lasts."},
    {0,"lockwidth",0,1,"Перемещайте DEPTH и следите за краями стереополя.","Move DEPTH and follow the edges of the stereo field."},
    {1,"matfront",0,4,"Смените материал передней стены. Слушайте яркость её отражения.","Change the front wall material. Listen to the brightness of its return."},
    {1,"matback",0,4,"Смените материал задней стены. Сравните окраску комнаты.","Change the rear wall material. Compare the colour of the room."},
    {1,"matleft",0,4,"Сравните левую стену в наушниках. Обратите внимание на асимметрию.","Compare left wall materials in headphones. Follow the asymmetry."},
    {1,"matright",0,4,"Сравните правую стену с левой при разных материалах.","Compare right and left returns with different materials."},
    {1,"matfloor",0,4,"Послушайте отражение от пола при смене покрытия.","Hear how the floor return changes with its surface."},
    {1,"matceiling",0,4,"Смените отделку потолка и сравните отражённый удар.","Change the ceiling material and compare the reflected hit."},
    {2,"eron",0,1,"Включите первые отражения. Когда становятся слышны границы комнаты?","Enable the early reflections. When do the room boundaries become audible?"},
    {3,"lateon",0,1,"Отключите хвост и послушайте оставшиеся отклики комнаты.","Mute the tail and listen for the room returns that remain."},
    {5,"modchar",0,3,"Сравните характер движения хвоста, сохраняя его скорость и глубину.","Compare movement patterns at fixed rate and depth."},
    {7,"tail",0,1,"Сравните обычный и атмосферный хвост на одном ударе.","Compare algorithmic and atmospheric tails on the same hit."},
    {7,"charlock",0,1,"Слушайте атмосферный хвост при изменении глубины с фиксацией характера.","Sweep depth with the atmospheric character lock engaged."},
    {8,"duckon",0,1,"Сравните реверберацию во время атаки и в паузе при включённом дакере.","Enable ducking and compare reverb under the attack and in the gap."},
    {8,"duckmode",0,2,"Сравните режимы детектора по тому, как возвращается хвост.","Compare detector modes by listening to the return of the tail."},
    {8,"scsource",0,1,"В DAW подайте голос на внешний sidechain. Остановите голос и послушайте восстановление хвоста.","Feed a voice to the external sidechain in your DAW. Stop it and listen to the tail recover."},
    {9,"rgon",0,1,"Сравните затухание узких призвуков с защитой и без неё.","Compare the decay of ringing frequencies with the guard on and off."},
    {9,"rgmode",0,2,"Сравните характер подавления резонансов в трёх режимах.","Compare how the three modes suppress resonances."},
    {9,"rgtarget",0,2,"Выберите слой для подавления. Меняется атака комнаты или позднее поле?","Choose the target layer. Does the room attack or late field change?"},
    {9,"rgmatch",0,1,"Сравните компенсацию уровня при работающей защите.","Compare level compensation with the resonance guard engaged."},
    {9,"quality",0,1,"Сравните LIVE и HQ на послезвучии. Проверьте задержку в рабочем хосте.","Compare LIVE and HQ on the tail. Inspect reported latency in the host."},
    {10,"hcon",0,1,"Включите окраску и прислушайтесь к обертонам малого.","Enable harmonic colour and listen for snare overtones."},
    {10,"hcchar",0,2,"Сравните характер насыщения при неизменном DRIVE.","Compare saturation character at a fixed drive."},
    {10,"hccomp",0,1,"Сравните уровни до и после насыщения, затем оцените тембр.","Compare levels across the saturation stage, then assess the timbre."},
    {10,"hcpos",0,1,"Сравните окраску сигнала на входе ревербератора и окраску готового хвоста.","Compare colouring the reverb input and colouring the resulting tail."},
    {10,"hcmode",0,1,"Сравните связанную стереообработку и раздельную окраску центра и краёв.","Compare stereo processing and independent mid/side saturation."},
    {11,"cpon",0,1,"Включите компрессор. Сравните атаку с оставшимся послезвучием.","Enable compression. Compare the attack against its sustain."},
    {11,"cprouting",0,1,"Сравните компрессию отражений и всего выходного сигнала.","Compare compression of the wet signal and the full output."},
    {11,"cphpfon",0,1,"Отфильтруйте низ в детекторе и следите за реакцией компрессора.","Filter bass from the detector and listen for the change in compression."},
    {12,"eqon",0,1,"Сравните отражения с выключенным и включённым эквалайзером.","Compare reflections with the equaliser off and on."},
    {12,"eqw1u",0,1,"Включите полосу WET и сравните окраску обработанного сигнала.","Enable the WET band and compare the colour of the processed signal."},
    {12,"eqw1b",0,1,"Обойдите одну полосу, сохраняя её настройки.","Bypass a single band while preserving its settings."},
    {12,"eqw1t",0,3,"Сравните форму фильтров в одной точке частотной шкалы.","Compare filter shapes at the same frequency."},
    {12,"eqw1d",0,1,"Включите Dynamic Cut и сравните удар с тихой частью хвоста.","Enable Dynamic Cut and compare the hit with the quiet tail."},
    {13,"engine",0,1,"Сравните движки 1.1 и 1.2 на одном источнике. Некоторые модули доступны в новом движке.","Compare the 1.1 and 1.2 engines on the same source. Some modules are available in the newer engine."},
    {13,"mode",0,1,"Сравните алгоритмический зал и свёртку с учебным импульсом.","Compare the algorithmic room and convolution with the lesson impulse."}
};
// Each practical page reuses a musical parameter of the isolated processor.
struct Activity { const char* name; Drill drill; };
inline constexpr Activity activities[] {
    {"Spatial Position",{1,"srcx",15,85,"Переместите источник влево и вправо. Затем сравните положение слушателя в главе EARLY.","Move the source left and right. Then compare listener positions in the EARLY chapter."}},
    {"Signal Rails",{13,"output",-12,0,"Меняйте OUTPUT. Сравните RMS входа и выхода учебного экземпляра ниже.","Adjust OUTPUT and compare input and output RMS on the lesson meters below."}},
    {"Preset Recall",{0,"decay",.5f,3,"Нажмите A и B для загрузки двух заводских пресетов в учебный экземпляр. Сравните их хвосты.","Press A and B to recall two factory presets in the lesson processor. Compare their tails."}},
    {"A/B",{0,"decay",.5f,3,"Установите время в A. Переключитесь на B, измените его и вернитесь к A.","Set the decay in A. Switch to B, change it, then return to A."}},
    {"Guard Delta",{9,"rgmax",0,12,"Сравните обычный выход и DELTA. В DELTA слышен сигнал, который убирает защита.","Compare the normal output and DELTA. DELTA plays the signal removed by the guard."}},
    {"WET / EARLY / LATE EQ",{12,"eqw1g",-9,6,"Сравните обработку одной частоты в раннем и позднем поле. Слушайте атаку и окончание.","Compare the same band on early and late returns. Listen to the attack and the ending."}}
};
inline constexpr int recordedCount = int(std::size(drills));
inline constexpr int firstActivity = recordedCount + int(std::size(switches));
inline constexpr int pageCount = firstActivity + int(std::size(activities));
inline const Drill& pageAt(int index) { return index<recordedCount ? drills[index] : index<firstActivity ? switches[index-recordedCount] : activities[index-firstActivity].drill; }
inline const std::array<int,pageCount>& readingOrder()
{
    static const auto sequence=[]{
        std::array<int,pageCount> result{};
        int position=0;
        for(int chapter=0;chapter<int(std::size(chapters));++chapter)
            for(int page=0;page<pageCount;++page)
                if(pageAt(page).chapter==chapter) result[size_t(position++)]=page;
        return result;
    }();
    return sequence;
}
}
