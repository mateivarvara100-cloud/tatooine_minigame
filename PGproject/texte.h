#pragma once
// texte.h - toate textele jocului, in romana si engleza. Un text nou = un rand nou aici.

#define TEXTELE(X) \
	X(TITLU,            "SEMNAL PIERDUT",                      "LOST SIGNAL") \
	X(SUBTITLU,         "Misiunea 01  ·  Tatooine",            "Mission 01  ·  Tatooine") \
	X(M_MISIUNE,        "Începe misiunea",                     "Start mission") \
	X(M_EXPLORARE,      "Explorare liberă",                    "Free roam") \
	X(M_LIMBA,          "Limba: română",                       "Language: English") \
	X(M_IESIRE,         "Ieșire",                              "Quit") \
	X(M_CONTINUA,       "Continuă",                            "Resume") \
	X(M_REIA,           "Reia misiunea",                       "Restart mission") \
	X(M_MENIU,          "Meniul principal",                    "Main menu") \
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
	X(TASTA_CLICK,      "Click",                               "Click") \
	X(TASTA_SPATIU,     "Spațiu",                              "Space") \
	X(OBIECTIV,         "OBIECTIV",                            "OBJECTIVE") \
	X(OBIECTIV_NOU,     "OBIECTIV NOU",                        "NEW OBJECTIVE") \
	X(O_CURIER,         "Vorbește cu curierul de la poartă",   "Talk to the courier at the gate") \
	X(O_RELEU,          "Ia memoria releului din piață",       "Take the memory core from the market relay") \
	X(O_PREDARE,        "Du memoria ofițerului de la poartă",  "Bring the memory core to the officer at the gate") \
	X(A_CURIER,         "Vorbește cu curierul",                "Talk to the courier") \
	X(A_RELEU,          "Ține apăsat: scoate memoria",         "Hold to remove the memory core") \
	X(A_OFITER,         "Predă memoria",                       "Hand over the memory core") \
	X(A_DESCHIDE,       "Deschide ușa",                        "Open the door") \
	X(A_INCHIDE,        "Închide ușa",                         "Close the door") \
	X(A_URCA,           "Urcă pe speeder",                     "Get on the speeder") \
	X(A_COBOARA,        "Coboară de pe speeder",               "Get off the speeder") \
	X(A_MAI_DEPARTE,    "Mai departe",                         "Next") \
	X(CURIER,           "CURIERUL",                            "COURIER") \
	X(OFITER,           "OFIȚERUL",                            "OFFICER") \
	X(D_CURIER_1,       "Nu trageți! Sunt curier, vin din piață.", \
	                    "Don't shoot! I'm a courier. I've come from the market.") \
	X(D_CURIER_2,       "Un releu defect a preluat droizii de pază. Nu mai ascultă de nimeni.", \
	                    "A faulty relay has taken over the guard droids. They don't obey anyone anymore.") \
	X(D_OFITER_1,       "Soldat, mergi în piață, scoate memoria releului și adu-mi-o aici.", \
	                    "Trooper, go to the market, pull the memory core out of the relay and bring it to me.") \
	X(D_OFITER_2,       "Asta e memoria releului? Bine lucrat, soldat.", \
	                    "Is that the relay's memory core? Good work, trooper.") \
	X(D_OFITER_3,       "Acum aflăm cine l-a stricat.", \
	                    "Now we find out who tampered with it.") \
	X(R_TIMP,           "Timp",                                "Time") \
	X(R_DRUM,           "Drum",                                "Route") \
	X(R_PE_JOS,         "Pe jos",                              "On foot") \
	X(R_CU_SPEEDER,     "Cu speederul",                        "By speeder") \
	X(R_FOCURI,         "Focuri trase",                        "Shots fired") \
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

int limba = 1;                        // 0 = romana, 1 = engleza (se schimba si din meniu)
const char* tx(Text t) { return texte[t][limba]; }
