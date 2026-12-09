#pragma once

// Shared by offline reference renders and the live lesson processor.
template<class Set>
void setAcademyScene (int chapter, const char* id, Set set)
{
    set ("tail",chapter == 7); set ("algo",1); set ("mix",55); set ("decay",1.3f);
    if (chapter == 2) set ("lateon",0);
    if (chapter == 3 || chapter == 5) { set ("eron",0); set ("mix",85); }
    if (chapter == 4) { set ("lfmult",2); set ("lmmult",0.5f); set ("hmmult",2); set ("hfmult",0.5f); }
    if (chapter == 8) { set ("duckon",1); set ("duckmode",2); set ("duckamount",13); set ("duckthresh",-19); }
    if (chapter == 9) { set ("rgon",1); set ("rgmax",9); set ("rglate",100); set ("rgearly",100); set ("rgtarget",0); set ("rgmode",1); set ("rgselect",0); set ("rgattack",5); set ("rgmatch",0); set ("mix",100); set ("decay",4); }
    if (chapter == 10) { set ("hcon",1); set ("hcmode",juce::String (id)=="hcdrive" ? 0 : 1); set ("hcdrive",60); set ("hcmdrive",60); set ("hcsdrive",60); }
    if (chapter == 11) { set ("cpon",1); set ("cprouting",1); set ("cpmthr",-35); set ("cpsthr",-38); set ("cpmratio",5); set ("cpsratio",5); }
    if (chapter == 12) { set ("eqon",1); set ("eqw1u",1); set ("eqw1t",juce::String (id)=="eqw1s" ? 3 : 0); set ("eqw1f",700); set ("eqw1g",-7); set ("eqw1d",juce::String (id)=="eqw1h" || juce::String (id)=="eqw1m"); set ("eqw1h",-42); }
}
