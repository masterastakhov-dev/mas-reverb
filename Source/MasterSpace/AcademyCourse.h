#pragma once
#include "AcademyHelp.h"

namespace academyCourse
{
struct Chapter { int page; const char *name, *ru, *en; };
inline constexpr Chapter chapters[] {
    {0,"MAIN","План источника","Placing the source"},
    {1,"SPACE","Геометрия комнаты","Room geometry"},
    {2,"EARLY","Первые отражения","Early reflections"},
    {3,"LATE","Текстура хвоста","Tail texture"},
    {4,"DECAY EQ","Затухание по частотам","Frequency-dependent decay"},
    {5,"MOD","Движение хвоста","Tail movement"},
    {6,"STEREO","Стереополе","Stereo field"},
    {8,"ATMOS","Атмосферный хвост","Atmospheric tail"},
    {9,"DUCKER","Место для вокала","Making room for vocals"},
    {10,"GUARD","Контроль резонансов","Controlling resonances"},
    {11,"COLOR","Гармоническая окраска","Harmonic colour"},
    {14,"COMP","Динамика центра и краёв","Mid and side dynamics"},
    {12,"REVERB EQ","Эквализация отражений","Equalising reflections"},
    {7,"ADVANCED","Импульсы и выход","Impulse responses and output"}
};
struct Drill { int chapter; const char *id; float a,b; const char *ru,*en; };
inline constexpr Drill drills[] {
    { 0, "depth", 10.0f, 75.0f, "На короткой фразе сравните передний и дальний планы. В каком варианте голос отделяется от стен?", "Compare near and far on a short phrase. Where does the voice stand apart from the walls?" },
    { 0, "mix", 15.0f, 85.0f, "Сравните долю атаки малого. В каком варианте легче указать на сам источник?", "Compare the snare attack. Which setting makes the source easier to locate?" },
    { 0, "decay", 0.5f, 3.0f, "Зациклите два аккорда. Найдите момент, когда первый хвост начинает мешать смене гармонии.", "Loop two chords. Find where the first tail starts to obscure the chord change." },
    { 0, "predelay", 5.0f, 45.0f, "На слоге с согласной найдите паузу между согласной и первым отражением.", "Use a consonant to locate the gap between the word and its reflection." },
    { 0, "erlevel", -18.0f, 0.0f, "После одиночного удара сравните границы помещения и послезвучие. Какой участок меняет эта ручка?", "Compare room boundaries and sustain after one hit. Which part does this control change?" },
    { 0, "latelevel", -18.0f, 0.0f, "После одиночного удара сравните границы помещения и послезвучие. Какой участок меняет эта ручка?", "Compare room boundaries and sustain after one hit. Which part does this control change?" },
    { 1, "roomw", 4.0f, 14.0f, "Зациклите редкие удары. Меняйте только один размер и слушайте интервалы между первыми откликами.", "Loop sparse hits. Change one dimension and listen to the spacing of the first returns." },
    { 1, "roomd", 4.0f, 18.0f, "Зациклите редкие удары. Меняйте только один размер и слушайте интервалы между первыми откликами.", "Loop sparse hits. Change one dimension and listen to the spacing of the first returns." },
    { 1, "roomh", 3.0f, 8.0f, "Зациклите редкие удары. Меняйте только один размер и слушайте интервалы между первыми откликами.", "Loop sparse hits. Change one dimension and listen to the spacing of the first returns." },
    { 1, "size", 25.0f, 80.0f, "Зациклите редкие удары. Меняйте только один размер и слушайте интервалы между первыми откликами.", "Loop sparse hits. Change one dimension and listen to the spacing of the first returns." },
    { 1, "srcx", 20.0f, 80.0f, "Проследите, с какой стороны приходит первый заметный отклик при переносе источника.", "Move the source and follow the first audible return from left to right." },
    { 2, "lisx", 25.0f, 75.0f, "Оставьте источник на месте. Как меняется картина отражений при перемещении слушателя?", "Leave the source in place. How do the reflections change as the listener moves?" },
    { 2, "lisy", 25.0f, 80.0f, "Оставьте источник на месте. Как меняется картина отражений при перемещении слушателя?", "Leave the source in place. How do the reflections change as the listener moves?" },
    { 2, "erdensity", 20.0f, 90.0f, "Уберите поздний хвост. На хлопке найдите переход от отдельных повторов к слитной поверхности.", "Mute the late tail. With a clap, find the transition from distinct taps to a diffuse surface." },
    { 2, "erdiffusion", 10.0f, 85.0f, "Уберите поздний хвост. На хлопке найдите переход от отдельных повторов к слитной поверхности.", "Mute the late tail. With a clap, find the transition from distinct taps to a diffuse surface." },
    { 2, "ercolor", -60.0f, 65.0f, "При выключенном LATE сравните отражения со звуком по центру. Меняется яркость или ширина?", "Mute LATE and compare the reflections against the centre. Is the change brightness or width?" },
    { 2, "erwidth", 25.0f, 145.0f, "При выключенном LATE сравните отражения со звуком по центру. Меняется яркость или ширина?", "Mute LATE and compare the reflections against the centre. Is the change brightness or width?" },
    { 2, "erstart", 0.0f, 35.0f, "Слушайте только EARLY на малом. Какие отражения исчезают, а какие просто сдвигаются позже?", "Isolate EARLY on a snare. Which returns disappear and which simply move later?" },
    { 2, "erstop", 45.0f, 175.0f, "Слушайте только EARLY на малом. Какие отражения исчезают, а какие просто сдвигаются позже?", "Isolate EARLY on a snare. Which returns disappear and which simply move later?" },
    { 2, "erpredelay", 0.0f, 60.0f, "Слушайте только EARLY на малом. Какие отражения исчезают, а какие просто сдвигаются позже?", "Isolate EARLY on a snare. Which returns disappear and which simply move later?" },
    { 3, "latedelay", 0.0f, 95.0f, "При выключенном EARLY послушайте, когда хвост появляется и когда становится плотным. Это два разных момента.", "Mute EARLY. Listen for when the tail starts and when it fills out. These are separate events." },
    { 3, "shape", 15.0f, 80.0f, "При выключенном EARLY послушайте, когда хвост появляется и когда становится плотным. Это два разных момента.", "Mute EARLY. Listen for when the tail starts and when it fills out. These are separate events." },
    { 3, "spread", 10.0f, 120.0f, "При выключенном EARLY послушайте, когда хвост появляется и когда становится плотным. Это два разных момента.", "Mute EARLY. Listen for when the tail starts and when it fills out. These are separate events." },
    { 3, "diffusion", 15.0f, 90.0f, "Сравните зернистость хвоста на последнем ударе. Затем повторите на ровном аккорде.", "Compare grain in the last drum tail, then repeat with a sustained chord." },
    { 3, "density", 20.0f, 90.0f, "Сравните зернистость хвоста на последнем ударе. Затем повторите на ровном аккорде.", "Compare grain in the last drum tail, then repeat with a sustained chord." },
    { 3, "latecolor", -65.0f, 60.0f, "Отключите EARLY. Следите за краями и тембром хвоста после отпускания клавиш.", "Mute EARLY. Follow the edges and tone of the tail after releasing the keys." },
    { 3, "latewidth", 30.0f, 160.0f, "Отключите EARLY. Следите за краями и тембром хвоста после отпускания клавиш.", "Mute EARLY. Follow the edges and tone of the tail after releasing the keys." },
    { 4, "lfmult", 0.4f, 2.0f, "Возьмите аккорд и отпустите. Какая область остаётся последней? Сравните с изменением общего DECAY.", "Release a chord. Which frequency region survives longest? Compare with changing overall DECAY." },
    { 4, "lmmult", 0.4f, 2.0f, "Возьмите аккорд и отпустите. Какая область остаётся последней? Сравните с изменением общего DECAY.", "Release a chord. Which frequency region survives longest? Compare with changing overall DECAY." },
    { 4, "hmmult", 0.4f, 2.0f, "Возьмите аккорд и отпустите. Какая область остаётся последней? Сравните с изменением общего DECAY.", "Release a chord. Which frequency region survives longest? Compare with changing overall DECAY." },
    { 4, "hfmult", 0.4f, 2.0f, "Возьмите аккорд и отпустите. Какая область остаётся последней? Сравните с изменением общего DECAY.", "Release a chord. Which frequency region survives longest? Compare with changing overall DECAY." },
    { 4, "xlow", 100.0f, 450.0f, "Сначала задайте соседним полосам разное время затухания. Перемещайте границу и слушайте, какие ноты переходят в длинный хвост.", "Set unequal decay times in adjacent bands. Sweep the crossover and listen for notes moving into the longer tail." },
    { 4, "xmid", 800.0f, 3200.0f, "Сначала задайте соседним полосам разное время затухания. Перемещайте границу и слушайте, какие ноты переходят в длинный хвост.", "Set unequal decay times in adjacent bands. Sweep the crossover and listen for notes moving into the longer tail." },
    { 4, "xhigh", 3500.0f, 9500.0f, "Сначала задайте соседним полосам разное время затухания. Перемещайте границу и слушайте, какие ноты переходят в длинный хвост.", "Set unequal decay times in adjacent bands. Sweep the crossover and listen for notes moving into the longer tail." },
    { 4, "lowcut", 50.0f, 350.0f, "Послушайте аккорд с басом и яркой атакой. Где освобождается место в миксе после фильтрации?", "Use a chord with bass and a bright attack. Where does filtering create room in the mix?" },
    { 4, "highcut", 2500.0f, 12000.0f, "Послушайте аккорд с басом и яркой атакой. Где освобождается место в миксе после фильтрации?", "Use a chord with bass and a bright attack. Where does filtering create room in the mix?" },
    { 5, "modrate", 0.2f, 2.0f, "Держите одну ноту при слышимой модуляции. Сравните скорость, размах, повторяемость и плавность движения.", "Hold a note with audible modulation. Compare the speed, excursion, regularity and smoothness of the movement." },
    { 5, "moddepth", 15.0f, 80.0f, "Держите одну ноту при слышимой модуляции. Сравните скорость, размах, повторяемость и плавность движения.", "Hold a note with audible modulation. Compare the speed, excursion, regularity and smoothness of the movement." },
    { 5, "modrandom", 10.0f, 85.0f, "Держите одну ноту при слышимой модуляции. Сравните скорость, размах, повторяемость и плавность движения.", "Hold a note with audible modulation. Compare the speed, excursion, regularity and smoothness of the movement." },
    { 5, "modsmooth", 10.0f, 90.0f, "Держите одну ноту при слышимой модуляции. Сравните скорость, размах, повторяемость и плавность движения.", "Hold a note with audible modulation. Compare the speed, excursion, regularity and smoothness of the movement." },
    { 6, "width", 30.0f, 150.0f, "Сравните в стерео, затем в моно. Отметьте, смещается ли центр, меняется ширина или связь между каналами.", "Compare in stereo, then mono. Does the centre move, does width change, or do the channels become less alike?" },
    { 6, "balance", -50.0f, 50.0f, "Сравните в стерео, затем в моно. Отметьте, смещается ли центр, меняется ширина или связь между каналами.", "Compare in stereo, then mono. Does the centre move, does width change, or do the channels become less alike?" },
    { 6, "crossfeed", 0.0f, 65.0f, "Сравните в стерео, затем в моно. Отметьте, смещается ли центр, меняется ширина или связь между каналами.", "Compare in stereo, then mono. Does the centre move, does width change, or do the channels become less alike?" },
    { 6, "decorr", 15.0f, 85.0f, "Сравните в стерео, затем в моно. Отметьте, смещается ли центр, меняется ширина или связь между каналами.", "Compare in stereo, then mono. Does the centre move, does width change, or do the channels become less alike?" },
    { 7, "bloom", 15.0f, 80.0f, "Выберите ATMOS TAIL. Отпустите аккорд и проследите за нарастанием, движением и верхом послезвучия.", "Select ATMOS TAIL. Release a chord and follow the swell, movement and high end of its sustain." },
    { 7, "motion", 10.0f, 80.0f, "Выберите ATMOS TAIL. Отпустите аккорд и проследите за нарастанием, движением и верхом послезвучия.", "Select ATMOS TAIL. Release a chord and follow the swell, movement and high end of its sustain." },
    { 7, "air", 15.0f, 85.0f, "Выберите ATMOS TAIL. Отпустите аккорд и проследите за нарастанием, движением и верхом послезвучия.", "Select ATMOS TAIL. Release a chord and follow the swell, movement and high end of its sustain." },
    { 8, "duckamount", 2.0f, 12.0f, "Включите DUCKER на фразе с паузой. Слушайте разборчивость слова и сверяйтесь с глубиной подавления.", "Enable DUCKER on a phrase with a gap. Listen for intelligibility and compare gain reduction." },
    { 8, "duckthresh", -44.0f, -18.0f, "Включите DUCKER на фразе с паузой. Слушайте разборчивость слова и сверяйтесь с глубиной подавления.", "Enable DUCKER on a phrase with a gap. Listen for intelligibility and compare gain reduction." },
    { 8, "duckratio", 2.0f, 7.0f, "Включите DUCKER на фразе с паузой. Слушайте разборчивость слова и сверяйтесь с глубиной подавления.", "Enable DUCKER on a phrase with a gap. Listen for intelligibility and compare gain reduction." },
    { 8, "ducksens", 20.0f, 85.0f, "Включите DUCKER на фразе с паузой. Слушайте разборчивость слова и сверяйтесь с глубиной подавления.", "Enable DUCKER on a phrase with a gap. Listen for intelligibility and compare gain reduction." },
    { 8, "duckattack", 3.0f, 75.0f, "Повторяйте короткое слово. Отметьте начало приглушения, паузу перед возвратом и скорость возвращения хвоста.", "Repeat a short word. Identify the start of ducking, the wait before recovery and the recovery speed." },
    { 8, "duckhold", 20.0f, 350.0f, "Повторяйте короткое слово. Отметьте начало приглушения, паузу перед возвратом и скорость возвращения хвоста.", "Repeat a short word. Identify the start of ducking, the wait before recovery and the recovery speed." },
    { 8, "duckrelease", 100.0f, 1200.0f, "Повторяйте короткое слово. Отметьте начало приглушения, паузу перед возвратом и скорость возвращения хвоста.", "Repeat a short word. Identify the start of ducking, the wait before recovery and the recovery speed." },
    { 8, "duckearly", 15.0f, 85.0f, "Сравните первые отражения и длинную часть во время вокала. Для спектральной ручки включите Spectral.", "Compare early reflections and sustain under a voice. Select Spectral for the spectral control." },
    { 8, "ducklate", 15.0f, 85.0f, "Сравните первые отражения и длинную часть во время вокала. Для спектральной ручки включите Spectral.", "Compare early reflections and sustain under a voice. Select Spectral for the spectral control." },
    { 8, "duckspectral", 10.0f, 85.0f, "Сравните первые отражения и длинную часть во время вокала. Для спектральной ручки включите Spectral.", "Compare early reflections and sustain under a voice. Select Spectral for the spectral control." },
    { 8, "sclowcut", 50.0f, 400.0f, "Подайте в детектор сигнал с басом и согласными. Какие звуки заставляют хвост пригибаться?", "Feed bass and consonants to the detector. Which sounds trigger the ducking?" },
    { 8, "schighcut", 2500.0f, 12000.0f, "Подайте в детектор сигнал с басом и согласными. Какие звуки заставляют хвост пригибаться?", "Feed bass and consonants to the detector. Which sounds trigger the ducking?" },
    { 9, "rgmax", 1.0f, 8.0f, "Включите GUARD на звенящей ноте. В DELTA найдите удаляемый тон, затем вернитесь к полному звучанию.", "Enable GUARD on a ringing note. Identify the removed tone in DELTA, then return to the full signal." },
    { 9, "rgsmooth", 20.0f, 85.0f, "Включите GUARD на звенящей ноте. В DELTA найдите удаляемый тон, затем вернитесь к полному звучанию.", "Enable GUARD on a ringing note. Identify the removed tone in DELTA, then return to the full signal." },
    { 9, "rgdetail", 20.0f, 85.0f, "Включите GUARD на звенящей ноте. В DELTA найдите удаляемый тон, затем вернитесь к полному звучанию.", "Enable GUARD on a ringing note. Identify the removed tone in DELTA, then return to the full signal." },
    { 9, "rgselect", 20.0f, 85.0f, "Включите GUARD на звенящей ноте. В DELTA найдите удаляемый тон, затем вернитесь к полному звучанию.", "Enable GUARD on a ringing note. Identify the removed tone in DELTA, then return to the full signal." },
    { 9, "rgearly", 15.0f, 85.0f, "Включите GUARD на звенящей ноте. В DELTA найдите удаляемый тон, затем вернитесь к полному звучанию.", "Enable GUARD on a ringing note. Identify the removed tone in DELTA, then return to the full signal." },
    { 9, "rglate", 15.0f, 85.0f, "Включите GUARD на звенящей ноте. В DELTA найдите удаляемый тон, затем вернитесь к полному звучанию.", "Enable GUARD on a ringing note. Identify the removed tone in DELTA, then return to the full signal." },
    { 9, "rgattack", 8.0f, 250.0f, "Чередуйте короткую и длинную ноты. Когда начинается подавление и успевает ли оно отпустить следующую ноту?", "Alternate short and long notes. When does reduction begin and does it release before the next note?" },
    { 9, "rgrelease", 60.0f, 800.0f, "Чередуйте короткую и длинную ноты. Когда начинается подавление и успевает ли оно отпустить следующую ноту?", "Alternate short and long notes. When does reduction begin and does it release before the next note?" },
    { 9, "rglow", 100.0f, 900.0f, "Передвигайте границу поиска GUARD. По DELTA проверьте, остался ли проблемный тон в зоне обработки.", "Move the GUARD search boundary. Use DELTA to check whether the ringing tone remains in range." },
    { 9, "rghigh", 3000.0f, 13000.0f, "Передвигайте границу поиска GUARD. По DELTA проверьте, остался ли проблемный тон в зоне обработки.", "Move the GUARD search boundary. Use DELTA to check whether the ringing tone remains in range." },
    { 10, "hcdrive", 10.0f, 75.0f, "Включите HARMONIC COLOR на чистой гитаре. Сравните обертоны на атаке и шероховатость затухания.", "Enable HARMONIC COLOR on clean guitar. Compare attack harmonics and roughness in the decay." },
    { 10, "hccolor", -55.0f, 65.0f, "Включите HARMONIC COLOR на чистой гитаре. Сравните обертоны на атаке и шероховатость затухания.", "Enable HARMONIC COLOR on clean guitar. Compare attack harmonics and roughness in the decay." },
    { 10, "hcmix", 15.0f, 85.0f, "Включите HARMONIC COLOR на чистой гитаре. Сравните обертоны на атаке и шероховатость затухания.", "Enable HARMONIC COLOR on clean guitar. Compare attack harmonics and roughness in the decay." },
    { 10, "hcmdrive", 15.0f, 75.0f, "Включите COLOR в M/S на стереопартии. Слушайте отдельно центр и боковую составляющую.", "Enable M/S COLOR on stereo material. Compare the centre and side texture separately." },
    { 10, "hcsdrive", 15.0f, 75.0f, "Включите COLOR в M/S на стереопартии. Слушайте отдельно центр и боковую составляющую.", "Enable M/S COLOR on stereo material. Compare the centre and side texture separately." },
    { 10, "hcmmix", 20.0f, 85.0f, "Включите COLOR в M/S на стереопартии. Слушайте отдельно центр и боковую составляющую.", "Enable M/S COLOR on stereo material. Compare the centre and side texture separately." },
    { 10, "hcsmix", 20.0f, 85.0f, "Включите COLOR в M/S на стереопартии. Слушайте отдельно центр и боковую составляющую.", "Enable M/S COLOR on stereo material. Compare the centre and side texture separately." },
    { 11, "cpmthr", -36.0f, -14.0f, "Включите COMP с раздельными MID/SIDE. Сравните начало сжатия на тихой и громкой ноте по индикатору GR.", "Enable independent MID/SIDE compression. Compare the onset of reduction on soft and loud notes using GR." },
    { 11, "cpsthr", -36.0f, -14.0f, "Включите COMP с раздельными MID/SIDE. Сравните начало сжатия на тихой и громкой ноте по индикатору GR.", "Enable independent MID/SIDE compression. Compare the onset of reduction on soft and loud notes using GR." },
    { 11, "cpmratio", 2.0f, 6.0f, "Включите COMP с раздельными MID/SIDE. Сравните начало сжатия на тихой и громкой ноте по индикатору GR.", "Enable independent MID/SIDE compression. Compare the onset of reduction on soft and loud notes using GR." },
    { 11, "cpsratio", 2.0f, 6.0f, "Включите COMP с раздельными MID/SIDE. Сравните начало сжатия на тихой и громкой ноте по индикатору GR.", "Enable independent MID/SIDE compression. Compare the onset of reduction on soft and loud notes using GR." },
    { 11, "cpmknee", 1.0f, 9.0f, "Включите COMP с раздельными MID/SIDE. Сравните начало сжатия на тихой и громкой ноте по индикатору GR.", "Enable independent MID/SIDE compression. Compare the onset of reduction on soft and loud notes using GR." },
    { 11, "cpsknee", 1.0f, 9.0f, "Включите COMP с раздельными MID/SIDE. Сравните начало сжатия на тихой и громкой ноте по индикатору GR.", "Enable independent MID/SIDE compression. Compare the onset of reduction on soft and loud notes using GR." },
    { 11, "cpmatk", 3.0f, 60.0f, "Добейтесь видимой компрессии. Слушайте передний край малого и восстановление поля между ударами.", "Establish visible gain reduction. Listen to the leading edge and the recovery between snare hits." },
    { 11, "cpsatk", 3.0f, 60.0f, "Добейтесь видимой компрессии. Слушайте передний край малого и восстановление поля между ударами.", "Establish visible gain reduction. Listen to the leading edge and the recovery between snare hits." },
    { 11, "cpmrel", 60.0f, 650.0f, "Добейтесь видимой компрессии. Слушайте передний край малого и восстановление поля между ударами.", "Establish visible gain reduction. Listen to the leading edge and the recovery between snare hits." },
    { 11, "cpsrel", 60.0f, 650.0f, "Добейтесь видимой компрессии. Слушайте передний край малого и восстановление поля между ударами.", "Establish visible gain reduction. Listen to the leading edge and the recovery between snare hits." },
    { 11, "cpmgain", 0.0f, 4.0f, "Включите COMP, для фильтра также SC HPF. Сравните центр и края под ударом бочки. Контролируйте пик выхода.", "Enable COMP and enable SC HPF for the filter exercise. Compare centre and sides under a kick; watch the output peak." },
    { 11, "cpsgain", 0.0f, 4.0f, "Включите COMP, для фильтра также SC HPF. Сравните центр и края под ударом бочки. Контролируйте пик выхода.", "Enable COMP and enable SC HPF for the filter exercise. Compare centre and sides under a kick; watch the output peak." },
    { 11, "cpmix", 20.0f, 85.0f, "Включите COMP, для фильтра также SC HPF. Сравните центр и края под ударом бочки. Контролируйте пик выхода.", "Enable COMP and enable SC HPF for the filter exercise. Compare centre and sides under a kick; watch the output peak." },
    { 11, "cphpf", 60.0f, 250.0f, "Включите COMP, для фильтра также SC HPF. Сравните центр и края под ударом бочки. Контролируйте пик выхода.", "Enable COMP and enable SC HPF for the filter exercise. Compare centre and sides under a kick; watch the output peak." },
    { 12, "eqw1f", 400.0f, 2400.0f, "Создайте полосу. Для частоты, усиления и Q выберите Bell, для крутизны — срез. Повторите в WET, EARLY и LATE.", "Create a band. Use Bell for frequency, gain and Q, and a cut filter for slope. Repeat in WET, EARLY and LATE." },
    { 12, "eqw1g", -6.0f, 3.0f, "Создайте полосу. Для частоты, усиления и Q выберите Bell, для крутизны — срез. Повторите в WET, EARLY и LATE.", "Create a band. Use Bell for frequency, gain and Q, and a cut filter for slope. Repeat in WET, EARLY and LATE." },
    { 12, "eqw1q", 0.7f, 4.0f, "Создайте полосу. Для частоты, усиления и Q выберите Bell, для крутизны — срез. Повторите в WET, EARLY и LATE.", "Create a band. Use Bell for frequency, gain and Q, and a cut filter for slope. Repeat in WET, EARLY and LATE." },
    { 12, "eqw1s", 0.0f, 2.0f, "Создайте полосу. Для частоты, усиления и Q выберите Bell, для крутизны — срез. Повторите в WET, EARLY и LATE.", "Create a band. Use Bell for frequency, gain and Q, and a cut filter for slope. Repeat in WET, EARLY and LATE." },
    { 12, "eqw1h", -48.0f, -18.0f, "Включите динамический Bell на звенящей ноте. Сравните тихий и громкий удары: когда и насколько проседает полоса?", "Enable a dynamic bell on a ringing note. Compare quiet and loud hits: when and how far does the band dip?" },
    { 12, "eqw1m", 1.0f, 5.0f, "Включите динамический Bell на звенящей ноте. Сравните тихий и громкий удары: когда и насколько проседает полоса?", "Enable a dynamic bell on a ringing note. Compare quiet and loud hits: when and how far does the band dip?" },
    { 13, "irlength", 25.0f, 95.0f, "Загрузите один IR. Сравните конец отклика после остановки входа, сохраняя один и тот же импульс.", "Load one IR. Compare the end of the response after the input stops using the same impulse." },
    { 13, "output", -9.0f, -3.0f, "На одинаковой фразе сравните показания OUTPUT и запас до перегрузки. Сохраните безопасную громкость мониторов.", "Compare output peaks and headroom on the same phrase. Keep monitoring volume comfortable." },
};
}

// These reference pairs measured below -35 dB relative difference in the source renders.
// Keep them available for comparison, but do not grade identification on this material.
inline bool hasGradedContrast (juce::StringRef id)
{
   #if MAS_ACADEMY_PERSONAL_SNARE
    static const auto subtle = juce::StringArray::fromLines (
        juce::String::fromUTF8 (AcademyAudio::subtle_txt, AcademyAudio::subtle_txtSize));
    return !subtle.contains (juce::String (id));
   #else
    static constexpr const char* subtle[] { "schighcut", "rgmax", "rgsmooth", "rgdetail", "rgselect", "rgearly", "rglate", "rgattack", "rgrelease", "rglow", "rghigh", "hcmix", "hcmdrive", "hcmmix", "hcsmix", "cpmknee", "cpsknee", "irlength" };
    for (const char* item : subtle) if (juce::String (id) == item) return false;
    return true;
   #endif
}

class AcademyWorkbook final : public juce::Component
{
public:
    AcademyWorkbook (juce::AudioProcessorValueTreeState& params, juce::PropertiesFile& saved, AcademyPlayer& transport)
        : parameters (params), progress (saved), player (transport)
    {
        for (auto* c : std::initializer_list<juce::Component*> { &chapters, &controls, &practice, &done, &next, &sampleA, &sampleB, &stop, &test }) addAndMakeVisible (*c);
        sampleA.onClick = [this] { auditionOrAnswer (false); };
        sampleB.onClick = [this] { auditionOrAnswer (true); };
        test.onClick = [this] {
            hiddenB = juce::Random::getSystemRandom().nextBool();
            testing = player.playTake (controls.getSelectedId()-1,hiddenB);
            feedback = testing ? 1 : 4;
            refresh();
        };
        stop.onClick = [this] { player.stop(); };
        chapters.onChange = [this] { populate(); };
        controls.onChange = [this] { remember(); };
        practice.onClick = [this] { if (onPractice) onPractice (academyCourse::chapters[current().chapter].page); };
        done.onClick = [this] { auto key = completionKey(); progress.setValue (key, !progress.getBoolValue (key)); refresh(); };
        next.onClick = [this] {
            auto index = controls.getSelectedId() % int (std::size (academyCourse::drills));
            select (index);
        };
        auto last = progress.getValue ("courseLast");
        setLanguage (true);
        for (int i = 0; i < int (std::size (academyCourse::drills)); ++i)
            if (last == academyCourse::drills[i].id) { select (i); break; }
    }
    std::function<void(int)> onPractice;
    void setLanguage (bool russian)
    {
        ru = russian;
        const int chosen = juce::jmax (0, controls.getSelectedId()-1);
        chapters.clear (juce::dontSendNotification);
        int n = 0;
        for (auto& ch : academyCourse::chapters) chapters.addItem (tr (ch.ru,ch.en), ++n);
        select (chosen);
    }
    void resized() override
    {
        const int half = getWidth()/2;
        chapters.setBounds (24,16,half-44,34); controls.setBounds (half+10,16,half-34,34);
        sampleA.setBounds (half+10,215,100,30); sampleB.setBounds (half+116,215,100,30); stop.setBounds (half+222,215,80,30); test.setBounds (half+308,215,half-332,30);
        practice.setBounds (24,getHeight()-54,half-44,36);
        done.setBounds (half+10,getHeight()-54,half/2-14,36);
        next.setBounds (half+half/2+2,getHeight()-54,half/2-26,36);
    }
    void paint (juce::Graphics& g) override
    {
        if (controls.getSelectedId() == 0) return;
        auto& d = current();
        auto* p = parameters.getParameter (d.id);
        if (!p) return;
        auto value = [p] (float plain) { return p->getText (p->convertTo0to1 (plain),32); };
        int half = getWidth()/2;
        g.fillAll (juce::Colour (0xff182734));
        auto line = [&] (juce::String s,int x,int y,int w,int h,float size,juce::Colour c,int lines) {
            g.setColour (c); g.setFont (size); g.drawFittedText (s,x,y,w,h,juce::Justification::centredLeft,lines,1.0f);
        };
        auto gold=juce::Colour (0xffddb779), white=juce::Colour (0xffe6edf3);
        line (p->getName (96),24,68,half-44,38,26,white,1);
        auto meaning=academyHelp::explanation (d.id,ru);
        line (meaning,24,108,half-44,86,17,white,4);
        line (tr ("Сравните на слух","Compare by ear"),half+10,76,half-34,28,18,gold,1);
        line (tr (d.ru,d.en),half+10,111,half-40,102,18,white,5);
        line (value (d.a)+"   →   "+value (d.b),24,203,half-44,40,25,gold,1);
        line (tr ("Нажмите A и B. Затем повторите сравнение на своём материале.","Play A and B. Then repeat the comparison on your own track."),24,246,half-44,62,15,white,3);
        int finished=0;
        for (auto& drill : academyCourse::drills)
            if (progress.getBoolValue ("courseDone_"+juce::String (drill.id))) ++finished;
        const auto result = feedback==1 ? tr ("Какое значение звучит? Выберите A или B.", "Which setting is playing? Choose A or B.")
                            : feedback==2 ? tr ("Верно. Теперь повторите на своём материале.", "Correct. Now repeat it on your own track.")
                            : feedback==3 ? tr ("Другой вариант. Сравните A и B ещё раз.", "It was the other setting. Compare A and B again.")
                            : feedback==4 ? tr ("Пример недоступен.", "Example unavailable.") : juce::String();
        line (result.isEmpty() && !hasGradedContrast(d.id) ? tr ("Тонкое изменение: проверьте на своём материале.", "Subtle change: check it on your own track.") : result,half+10,282,half-34,28,15,white,1);
        line (tr ("Пройдено  ","Completed  ")+juce::String(finished)+" / "+juce::String(int(std::size(academyCourse::drills))),half+10,247,half-34,38,16,gold,1);
    }
private:
    juce::AudioProcessorValueTreeState& parameters;
    juce::PropertiesFile& progress;
    AcademyPlayer& player;
    juce::TextButton sampleA { "A" }, sampleB { "B" }, stop, test;
    bool testing=false, hiddenB=false;
    int feedback=0;
    void auditionOrAnswer (bool b)
    {
        if (testing)
        {
            testing=false; player.stop(); feedback=(b==hiddenB)?2:3;
            if (feedback==2) progress.setValue (completionKey(),true);
        }
        else feedback=player.playTake (controls.getSelectedId()-1,b)?0:4;
        refresh();
    }
    juce::ComboBox chapters,controls;
    juce::TextButton practice,done,next;
    bool ru=true;
    juce::String tr(const char* r,const char* e) const {return juce::String::fromUTF8(ru?r:e);}
    const academyCourse::Drill& current() const { return academyCourse::drills[controls.getSelectedId()-1]; }
    juce::String completionKey() const {return "courseDone_"+juce::String(current().id);}
    void select(int i)
    {
        chapters.setSelectedId (academyCourse::drills[i].chapter+1,juce::dontSendNotification);
        populate (i);
    }
    void populate(int preferred=-1)
    {
        controls.clear (juce::dontSendNotification);
        for (int i=0;i<int(std::size(academyCourse::drills));++i)
        {
            auto& d=academyCourse::drills[i];
            if (d.chapter+1 == chapters.getSelectedId())
                if (auto* p=parameters.getParameter (d.id)) controls.addItem (p->getName(96),i+1);
        }
        if (preferred>=0) controls.setSelectedId(preferred+1,juce::dontSendNotification);
        if (!controls.getSelectedId()) controls.setSelectedItemIndex(0,juce::dontSendNotification);
        remember();
    }
    void remember()
    {
        if (!controls.getSelectedId()) return;
        player.stop(); testing=false; feedback=0;
        progress.setValue ("courseLast",current().id);
        refresh();
    }
    void refresh()
    {
        sampleA.setButtonText (testing ? juce::String ("A") : tr ("Слушать A","Listen A")); sampleB.setButtonText (testing ? juce::String ("B") : tr ("Слушать B","Listen B"));
        test.setEnabled (hasGradedContrast(current().id));
        test.setButtonText (tr ("Тест на слух","Ear test"));
        stop.setButtonText (tr ("Стоп","Stop"));
        practice.setButtonText (tr("К ручке","Open controls")+" · "+academyCourse::chapters[current().chapter].name);
        done.setButtonText (progress.getBoolValue(completionKey()) ? tr("Пройдено ✓","Completed ✓") : tr("Отметить пройденным","Mark complete"));
        next.setButtonText (tr("Следующая ручка →","Next control →"));
        repaint();
    }
};
