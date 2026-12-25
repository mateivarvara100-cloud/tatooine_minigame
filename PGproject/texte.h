#pragma once

#define TEXTELE(X) \
	X(TITLU,            "SEMNAL PIERDUT",                      "LOST SIGNAL") \
	X(SUBTITLU,         "Misiunea 01  ·  Tatooine",            "Mission 01  ·  Tatooine") \
	X(M_MISIUNE,        "Începe misiunea",                     "Start mission") \
	X(M_EXPLORARE,      "Explorare liberă",                    "Free roam") \
	X(M_LIMBA,          "Limba: română",                       "Language: English") \
	X(M_SUNET_DA,       "Sunet: pornit",                       "Sound: on") \
	X(M_SUNET_NU,       "Sunet: oprit",                        "Sound: off") \
	X(M_IESIRE,         "Ieșire",                              "Quit") \
	X(M_CONTINUA,       "Continuă",                            "Resume") \
	X(M_REIA,           "Reia misiunea",                       "Restart mission") \
	X(M_MENIU,          "Meniul principal",                    "Main menu") \
	X(M_PUNCT,          "Reia de la ultimul punct",            "Continue from checkpoint") \
	X(M_DIN_NOU,        "Joacă din nou",                       "Play again") \
	X(PAUZA_TITLU,      "PAUZĂ",                               "PAUSED") \
	X(GATA_TITLU,       "MISIUNE ÎNDEPLINITĂ",                 "MISSION COMPLETE") \
	X(PIERDUT_TITLU,    "MISIUNE EȘUATĂ",                      "MISSION FAILED") \
	X(COMENZI,          "COMENZI",                             "CONTROLS") \
	X(C_MERS,           "Mers",                                "Move") \
	X(C_ALERGARE,       "Alergare",                            "Run") \
	X(C_SALT,           "Salt",                                "Jump") \
	X(C_FOC,            "Foc",                                 "Fire") \
	X(C_FOLOSESTE,      "Vorbește, ia, deschide",              "Talk, take, open") \
	X(C_SPEEDER,        "Urcă pe speeder, coboară",            "Get on or off the speeder") \
	X(C_LANTERNA,       "Lanternă",                            "Flashlight") \
	X(C_PAUZA,          "Pauză",                               "Pause") \
	X(C_ECRAN,          "Ecran complet",                       "Fullscreen") \
	X(C_CAMERA,         "Cameră liberă, tur automat",          "Free camera, camera tour") \
	X(C_EFECTE,         "Ceață, furtună, strălucire",          "Fog, sandstorm, bloom") \
	X(TASTA_CLICK,      "Click",                               "Click") \
	X(TASTA_SPATIU,     "Spațiu",                              "Space") \
	X(OBIECTIV,         "OBIECTIV",                            "OBJECTIVE") \
	X(OBIECTIV_NOU,     "OBIECTIV NOU",                        "NEW OBJECTIVE") \
	X(O_CURIER,         "Vorbește cu curierul de la poartă",   "Talk to the courier at the gate") \
	X(O_RELEU,          "Ia memoria releului din piață",       "Take the memory core from the market relay") \
	X(O_DROIZI,         "Distruge droizii de la releu sau oprește-le rețeaua", "Destroy the relay droids or shut down their network") \
	X(O_BARMAN,         "Opțional: ia codul droizilor de la barman", "Optional: get the droid code from the barman") \
	X(O_PANOU,          "Opțional: folosește codul la panou",  "Optional: use the code at the control panel") \
	X(O_PREDARE,        "Du memoria ofițerului de la poartă",  "Bring the memory core to the officer at the gate") \
	X(A_CURIER,         "Vorbește cu curierul",                "Talk to the courier") \
	X(A_BARMAN,         "Vorbește cu barmanul",                "Talk to the barman") \
	X(A_PANOU,          "Ține apăsat: oprește rețeaua de droizi", "Hold to shut down the droid network") \
	X(A_PANOU_COD,      "Panoul cere un cod. Îl are barmanul din cantină.", "The panel needs a code. The cantina barman has it.") \
	X(A_RELEU_BLOCAT,   "Releul e blocat cât timp droizii sunt pe rețea", "The relay is locked while the droids are online") \
	X(A_RELEU,          "Ține apăsat: scoate memoria",         "Hold to remove the memory core") \
	X(A_OFITER,         "Predă memoria",                       "Hand over the memory core") \
	X(A_DESCHIDE,       "Deschide ușa",                        "Open the door") \
	X(A_INCHIDE,        "Închide ușa",                         "Close the door") \
	X(A_URCA,           "Urcă pe speeder",                     "Get on the speeder") \
	X(A_COBOARA,        "Coboară de pe speeder",               "Get off the speeder") \
	X(A_MAI_DEPARTE,    "Mai departe",                         "Next") \
	X(CURIER,           "CURIERUL",                            "COURIER") \
	X(BARMAN,           "BARMANUL",                            "BARMAN") \
	X(OFITER,           "OFIȚERUL",                            "OFFICER") \
	X(D_CURIER_1,       "Nu trageți! Sunt curier, vin din piață.", \
	                    "Don't shoot! I'm a courier. I've come from the market.") \
	X(D_CURIER_2,       "Un releu defect a preluat droizii de pază. Nu mai ascultă de nimeni.", \
	                    "A faulty relay has taken over the guard droids. They don't obey anyone anymore.") \
	X(D_OFITER_1,       "Soldat, mergi în piață, scoate memoria releului și adu-mi-o.", \
	                    "Trooper, go to the market, pull the memory core out of the relay and bring it to me.") \
	X(D_OFITER_4,       "Trei droizi păzesc releul. Barmanul din cantină are codul care îi oprește. Sau folosește blasterul.", \
	                    "Three droids guard it. The cantina barman has the code that shuts them down. Or use your blaster.") \
	X(D_BARMAN_1,       "Droizii ăia îmi sperie clienții. Îți dau codul, dar nu l-ai aflat de la mine.", \
	                    "Those droids scare off my customers. I'll give you the code, but you didn't get it from me.") \
	X(D_BARMAN_2,       "Panoul lor e în spatele casei rotunde de lângă piață. Ocolește, ca să nu te vadă.", \
	                    "Their control panel is behind the round house by the market. Go around so they don't see you.") \
	X(D_OFITER_2,       "Asta e memoria releului? Bine lucrat, soldat.", \
	                    "Is that the relay's memory core? Good work, trooper.") \
	X(D_OFITER_3,       "Acum aflăm cine l-a stricat.", \
	                    "Now we find out who tampered with it.") \
	X(R_TIMP,           "Timp",                                "Time") \
	X(R_DRUM,           "Drum",                                "Route") \
	X(R_PE_JOS,         "Pe jos",                              "On foot") \
	X(R_CU_SPEEDER,     "Cu speederul",                        "By speeder") \
	X(R_FOCURI,         "Focuri trase",                        "Shots fired") \
	X(R_PRECIZIE,       "Precizie",                            "Accuracy") \
	X(R_DROIZI,         "Droizi distruși",                     "Droids destroyed") \
	X(R_RELUARI,        "Reluări",                             "Retries") \
	X(R_CEL_MAI_BUN,    "cel mai bun",                         "best") \
	X(R_RECORD,         "RECORD NOU",                          "NEW BEST TIME") \
	X(R_FARA_ALARMA,    "FĂRĂ ALARMĂ",                         "NO ALARM") \
	X(V_VIATA,          "VIAȚĂ",                               "HEALTH") \
	X(V_BLASTER,        "BLASTER",                             "BLASTER") \
	X(V_SUPRAINCALZIT,  "SUPRAÎNCĂLZIT",                       "OVERHEATED") \
	X(V_DROIZI,         "DROIZI",                              "DROIDS") \
	X(V_APEL,           "DROIDUL CHEAMĂ AJUTOR",               "DROID CALLING FOR HELP") \
	X(S_ALARMA,         "Alarmă! Toți droizii vin spre tine.", "Alarm! Every droid is coming for you.") \
	X(S_COD,            "Ai codul. Panoul e în spatele casei rotunde.", "You have the code. The panel is behind the round house.") \
	X(S_RETEA,          "Rețeaua e oprită. Droizii nu mai atacă.", "Network down. The droids are offline.") \
	X(S_RELEU_LIBER,    "Toți droizii sunt distruși. Releul e liber.", "All droids destroyed. The relay is clear.") \
	X(S_VANATORI,       "Droizi vânători! Adu memoria la poartă.", "Hunter droids! Get the memory core to the gate.") \
	X(S_FURTUNA,        "Vine furtuna de nisip! Nici droizii nu mai văd departe.", "Sandstorm! The droids can't see far either.") \
	X(V_SALVAT,         "PUNCT SALVAT",                        "CHECKPOINT") \
	X(S_SUB_ATAC,       "Scapă mai întâi de droizi.",          "Get rid of the droids first.") \
	X(R_FARA_FOCURI,    "FĂRĂ FOCURI",                         "NO SHOTS FIRED")

enum Text {
#define X(nume, ro, en) T_##nume,
	TEXTELE(X)
#undef X
	NR_TEXTE
};

static const char* const texte[NR_TEXTE][2] = {
#define X(nume, ro, en) { ro, en },
	TEXTELE(X)
#undef X
};

int limba = 1;
const char* tx(Text t) { return texte[t][limba]; }
