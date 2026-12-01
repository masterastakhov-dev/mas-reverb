#pragma once
namespace academyHelp
{
struct Tip { const char* id; const char* ru; const char* en; };
inline constexpr Tip tips[] {
    {"eqw1f","Выбирает частоту полосы.","Places the band on the frequency axis."},
    {"eqw1g","Поднимает или ослабляет выбранную область.","Boosts or cuts the selected region."},
    {"eqw1q","Чем выше Q, тем уже область вокруг центральной частоты.","Higher Q narrows the region around the centre frequency."},
    {"eqw1s","Меняет крутизну среза фильтра.","Sets the roll-off of a cut filter."},
    {"eqw1h","Определяет уровень срабатывания динамической полосы.","Sets the trigger level for the dynamic band."},
    {"eqw1m","Ограничивает максимальное подавление динамической полосы.","Caps the reduction applied by the dynamic band."},
    {"depth","Перемещает источник в глубину. Слушайте, как отражения меняют ощущение расстояния.","Moves the source into the room. Listen to the reflected sound as distance increases."},
    {"predelay","Задерживает начало отражений. Увеличьте паузу, чтобы отделить атаку от комнаты.","Delays the reflections. Increase the gap to separate the attack from the room."},
    {"decay","Задаёт время затухания. Слушайте, сколько остаётся хвоста между фразами.","Sets the decay time. Listen for the tail between phrases."},
    {"erlevel","Уровень ранних отражений. Они помогают услышать границы помещения.","Sets early reflection level. Listen for the boundaries of the room."},
    {"latelevel","Уровень позднего хвоста. Добавьте его, чтобы заполнить паузы.","Sets late reverb level. Raise it to fill the spaces between notes."},
    {"mix","Баланс прямого и обработанного сигнала. При 100 % слышен только обработанный сигнал.","Blends dry and wet signals. At 100% only the processed sound is heard."},
    {"bloom","Управляет нарастанием атмосферного хвоста после атаки.","Shapes the rise of the atmospheric tail after the attack."},
    {"irlength","Меняет длительность импульсного отклика. Сравните окончание хвоста.","Changes the impulse response length. Listen to the end of the tail."},
    {"size","Меняет масштаб виртуальной комнаты.","Scales the virtual room."},
    {"width","Меняет ширину стереопространства.","Changes the stereo width of the space."},
    {"cpmgain","Компенсирует уровень после сжатия выбранного канала M/S.","Adjusts the level of this M/S channel after compression."},
    {"cpsgain","Компенсирует уровень после сжатия выбранного канала M/S.","Adjusts the level of this M/S channel after compression."},
    {"cpmknee","Смягчает переход к компрессии вблизи порога.","Softens the onset of compression around the threshold."},
    {"cpsknee","Смягчает переход к компрессии вблизи порога.","Softens the onset of compression around the threshold."},
    {"hcmix","Смешивает обработанный и исходный сигнал этого модуля.","Blends the processed and original signal in this module."},
    {"hcmmix","Смешивает обработанный и исходный сигнал этого модуля.","Blends the processed and original signal in this module."},
    {"hcsmix","Смешивает обработанный и исходный сигнал этого модуля.","Blends the processed and original signal in this module."},
    {"cpmix","Смешивает обработанный и исходный сигнал этого модуля.","Blends the processed and original signal in this module."},
    {"hcdrive","Меняет интенсивность насыщения. Слушайте появление обертонов.","Changes saturation drive. Listen for added overtones."},
    {"hcmdrive","Меняет интенсивность насыщения. Слушайте появление обертонов.","Changes saturation drive. Listen for added overtones."},
    {"hcsdrive","Меняет интенсивность насыщения. Слушайте появление обертонов.","Changes saturation drive. Listen for added overtones."},
    {"rglow","Задаёт границу частотного диапазона поиска резонансов.","Sets a frequency boundary for resonance detection."},
    {"rghigh","Задаёт границу частотного диапазона поиска резонансов.","Sets a frequency boundary for resonance detection."},
    {"rgsmooth","Настраивает выделение резонансов. Слушайте разницу через DELTA.","Shapes resonance detection. Use DELTA to hear what is being removed."},
    {"rgdetail","Настраивает выделение резонансов. Слушайте разницу через DELTA.","Shapes resonance detection. Use DELTA to hear what is being removed."},
    {"rgselect","Настраивает выделение резонансов. Слушайте разницу через DELTA.","Shapes resonance detection. Use DELTA to hear what is being removed."},
    {"rgmax","Ограничивает или масштабирует подавление резонансов в выбранном слое.","Limits or scales resonance reduction in this layer."},
    {"rgearly","Ограничивает или масштабирует подавление резонансов в выбранном слое.","Limits or scales resonance reduction in this layer."},
    {"rglate","Ограничивает или масштабирует подавление резонансов в выбранном слое.","Limits or scales resonance reduction in this layer."},
    {"sclowcut","Фильтрует управляющий сигнал детектора.","Filters the signal that drives the detector."},
    {"schighcut","Фильтрует управляющий сигнал детектора.","Filters the signal that drives the detector."},
    {"cphpf","Фильтрует управляющий сигнал детектора.","Filters the signal that drives the detector."},
    {"ducksens","Меняет чувствительность детектора к входной фразе.","Changes detector sensitivity to the incoming phrase."},
    {"duckhold","Удерживает приглушение перед восстановлением хвоста.","Holds the ducking before the tail recovers."},
    {"duckrelease","Задаёт время восстановления уровня после срабатывания.","Sets how quickly gain returns after reduction."},
    {"rgrelease","Задаёт время восстановления уровня после срабатывания.","Sets how quickly gain returns after reduction."},
    {"cpmrel","Задаёт время восстановления уровня после срабатывания.","Sets how quickly gain returns after reduction."},
    {"cpsrel","Задаёт время восстановления уровня после срабатывания.","Sets how quickly gain returns after reduction."},
    {"duckattack","Задаёт скорость реакции на начало ноты.","Sets how quickly gain reduction responds to the onset of a note."},
    {"rgattack","Задаёт скорость реакции на начало ноты.","Sets how quickly gain reduction responds to the onset of a note."},
    {"cpmatk","Задаёт скорость реакции на начало ноты.","Sets how quickly gain reduction responds to the onset of a note."},
    {"cpsatk","Задаёт скорость реакции на начало ноты.","Sets how quickly gain reduction responds to the onset of a note."},
    {"duckratio","Определяет силу сжатия выше порога.","Sets compression strength above the threshold."},
    {"cpmratio","Определяет силу сжатия выше порога.","Sets compression strength above the threshold."},
    {"cpsratio","Определяет силу сжатия выше порога.","Sets compression strength above the threshold."},
    {"duckthresh","Порог срабатывания. Опускайте его, пока не услышите действие на громких нотах.","Sets the trigger threshold. Lower it until louder notes engage the processing."},
    {"cpmthr","Порог срабатывания. Опускайте его, пока не услышите действие на громких нотах.","Sets the trigger threshold. Lower it until louder notes engage the processing."},
    {"cpsthr","Порог срабатывания. Опускайте его, пока не услышите действие на громких нотах.","Sets the trigger threshold. Lower it until louder notes engage the processing."},
    {"duckamount","Задаёт степень приглушения соответствующей части реверберации во время фразы.","Sets how far this part of the reverb ducks during a phrase."},
    {"duckearly","Задаёт степень приглушения соответствующей части реверберации во время фразы.","Sets how far this part of the reverb ducks during a phrase."},
    {"ducklate","Задаёт степень приглушения соответствующей части реверберации во время фразы.","Sets how far this part of the reverb ducks during a phrase."},
    {"duckspectral","Задаёт степень приглушения соответствующей части реверберации во время фразы.","Sets how far this part of the reverb ducks during a phrase."},
    {"air","Меняет воздушность верхних частот атмосферного хвоста.","Shapes the airy top end of the atmospheric tail."},
    {"balance","Меняет распределение отражений между каналами. Сравните центр и края стереополя.","Shapes the reflections across channels. Compare the centre and edges."},
    {"crossfeed","Меняет распределение отражений между каналами. Сравните центр и края стереополя.","Shapes the reflections across channels. Compare the centre and edges."},
    {"decorr","Меняет распределение отражений между каналами. Сравните центр и края стереополя.","Shapes the reflections across channels. Compare the centre and edges."},
    {"modrandom","Меняет характер движения модуляции. Слушайте устойчивую ноту.","Shapes modulation movement. Listen on a sustained note."},
    {"modsmooth","Меняет характер движения модуляции. Слушайте устойчивую ноту.","Shapes modulation movement. Listen on a sustained note."},
    {"moddepth","Меняет интенсивность движения хвоста на протяжных нотах.","Changes how strongly the tail moves on sustained notes."},
    {"motion","Меняет интенсивность движения хвоста на протяжных нотах.","Changes how strongly the tail moves on sustained notes."},
    {"modrate","Задаёт скорость движения модуляции хвоста.","Sets the speed of modulation in the tail."},
    {"output","Задаёт выходной уровень. Следите за пиками справа.","Sets output gain. Watch the output peak meter."},
    {"lowcut","Устанавливает частоту среза фильтра отражённого сигнала.","Sets the filter cutoff on the reflected sound."},
    {"highcut","Устанавливает частоту среза фильтра отражённого сигнала.","Sets the filter cutoff on the reflected sound."},
    {"xlow","Задаёт границу между соседними полосами времени затухания.","Sets the crossover between adjacent decay bands."},
    {"xmid","Задаёт границу между соседними полосами времени затухания.","Sets the crossover between adjacent decay bands."},
    {"xhigh","Задаёт границу между соседними полосами времени затухания.","Sets the crossover between adjacent decay bands."},
    {"lfmult","Множитель времени затухания в этой полосе. Слушайте тембр в конце фразы.","Scales decay time in this band. Listen to the tone at the end of a phrase."},
    {"lmmult","Множитель времени затухания в этой полосе. Слушайте тембр в конце фразы.","Scales decay time in this band. Listen to the tone at the end of a phrase."},
    {"hmmult","Множитель времени затухания в этой полосе. Слушайте тембр в конце фразы.","Scales decay time in this band. Listen to the tone at the end of a phrase."},
    {"hfmult","Множитель времени затухания в этой полосе. Слушайте тембр в конце фразы.","Scales decay time in this band. Listen to the tone at the end of a phrase."},
    {"erpredelay","Сдвигает начало выбранного слоя относительно атаки.","Offsets the onset of this layer relative to the attack."},
    {"latedelay","Сдвигает начало выбранного слоя относительно атаки.","Offsets the onset of this layer relative to the attack."},
    {"erstart","Задаёт границу временного окна ранних отражений.","Sets a boundary of the early-reflection time window."},
    {"erstop","Задаёт границу временного окна ранних отражений.","Sets a boundary of the early-reflection time window."},
    {"ercolor","Меняет тембральную окраску выбранного слоя.","Changes the tonal colour of this layer."},
    {"latecolor","Меняет тембральную окраску выбранного слоя.","Changes the tonal colour of this layer."},
    {"hccolor","Меняет тембральную окраску выбранного слоя.","Changes the tonal colour of this layer."},
    {"erwidth","Меняет ширину выбранной части отражённого сигнала.","Adjusts the stereo width of this part of the reflected sound."},
    {"latewidth","Меняет ширину выбранной части отражённого сигнала.","Adjusts the stereo width of this part of the reflected sound."},
    {"shape","Меняет развитие позднего поля после атаки. Сравните первые мгновения хвоста.","Shapes the late field after the attack. Compare the onset of the tail."},
    {"spread","Меняет развитие позднего поля после атаки. Сравните первые мгновения хвоста.","Shapes the late field after the attack. Compare the onset of the tail."},
    {"density","Меняет плотность отражений. Слушайте промежутки между ними.","Changes reflection density. Listen to the gaps between echoes."},
    {"erdensity","Меняет плотность отражений. Слушайте промежутки между ними.","Changes reflection density. Listen to the gaps between echoes."},
    {"diffusion","Рассеивает отражения. Слушайте переход от отдельных повторов к слитной текстуре.","Scatters reflections. Listen for echoes blending into a smoother texture."},
    {"erdiffusion","Рассеивает отражения. Слушайте переход от отдельных повторов к слитной текстуре.","Scatters reflections. Listen for echoes blending into a smoother texture."},
    {"lisx","Перемещает точку прослушивания. Сравните рисунок отражений.","Moves the listening position. Compare the pattern of reflections."},
    {"lisy","Перемещает точку прослушивания. Сравните рисунок отражений.","Moves the listening position. Compare the pattern of reflections."},
    {"srcx","Сдвигает источник между левой и правой стенами.","Moves the source between the left and right walls."},
    {"roomw","Меняет расстояние между стенами по выбранной оси. Слушайте интервалы между отражениями.","Changes room dimensions on this axis. Listen to the spacing of reflections."},
    {"roomd","Меняет расстояние между стенами по выбранной оси. Слушайте интервалы между отражениями.","Changes room dimensions on this axis. Listen to the spacing of reflections."},
    {"roomh","Меняет расстояние между стенами по выбранной оси. Слушайте интервалы между отражениями.","Changes room dimensions on this axis. Listen to the spacing of reflections."},
};
inline juce::String explanation (juce::String id, bool ru)
{
    for (auto& tip : tips) if (id == tip.id) return juce::String::fromUTF8 (ru ? tip.ru : tip.en);
    return {};
}
inline void apply (juce::Component& component, juce::AudioProcessorValueTreeState& parameters, bool ru)
{
    auto id = component.getProperties()["academyParam"].toString();
    if (auto* slider = dynamic_cast<juce::Slider*> (&component))
        if (auto* param = parameters.getParameter (id))
        {
            auto help = param->getName (96);
            for (auto& tip : tips)
                if (id == tip.id) { help += " — " + juce::String::fromUTF8 (ru ? tip.ru : tip.en); break; }
            slider->setTooltip (help);
        }
    for (auto* child : component.getChildren()) apply (*child, parameters, ru);
}
}
