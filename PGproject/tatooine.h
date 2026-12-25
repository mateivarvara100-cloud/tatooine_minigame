// ===================================================================================
// Tatooine: satul de langa baza imperiala, desertul din jur si locuitorii lor.
// Fiecare TIP de obiect are modelul lui in objects/<fisier>/<fisier>.obj si variabila lui gps::Model3D in main.cpp.
// Tabelele de mai jos spun unde se deseneaza fiecare copie: tip, x, y, z, unghi in jurul axei Y (grade).
// Desenarea: model = translate(x, y, z) * rotate(unghi, Y)  (functia deseneazaPlasari din main.cpp).
// ===================================================================================
#pragma once

// tipurile de obiecte (aceeasi ordine ca in vectorul modeleTatooine din main.cpp)
enum TipObiect {
	ARCADA,        // arcada.obj - arcada de la intrarile in sat
	CASA1A,        // casa1a.obj - casa cu cupola (varianta 1)
	CASA1B,        // casa1b.obj - casa cu cupola (varianta 2)
	CASA2,         // casa2.obj - casa dreptunghiulara cu terasa
	CASA3,         // casa3.obj - casa mare cu doua cupole
	CILINDRU,      // cilindru.obj - turn rotund
	COLIBA,        // coliba.obj - coliba mica
	CORT,          // cort.obj - cort de piata
	HALA,          // hala.obj - hala / depozit
	LAZI,          // lazi.obj - gramada de lazi
	MARE,          // mare.obj - cladirea mare (hangar)
	REZERVOR,      // rezervor.obj - rezervor de apa
	TARABA,        // taraba.obj - taraba de piata
	TURN,          // turn.obj - turnul de paza
	VAPORATOR,     // vap.obj - vaporator de umezeala
	CASA_V2,       // casa_v2.obj - casa de ferma (Tatooine house V2)
	CANTINA,       // cantina.obj - cantina din Mos Eisley
	LARS,          // lars.obj - casa familiei Lars
	SANDCRAWLER,   // sandcrawler.obj - sandcrawler-ul jawa
	STALP,         // stalp.obj - stalp electric
	FALEZA,        // faleza.obj - faleza de stanca
	PIATRA_MARE1,  // piatra_mare1.obj - stanca mare 1
	PIATRA_MARE2,  // piatra_mare2.obj - stanca mare 2
	PIATRA_MARE3,  // piatra_mare3.obj - stanca mare 3
	PIATRA_MEDIE1, // piatra_medie1.obj - piatra medie 1
	PIATRA_MEDIE2, // piatra_medie2.obj - piatra medie 2
	PIATRA_MEDIE3, // piatra_medie3.obj - piatra medie 3
	PIATRA_MICA1,  // piatra_mica1.obj - piatra mica 1
	PIATRA_MICA2,  // piatra_mica2.obj - piatra mica 2
	JAWA,          // jawa.obj - jawa
	TUSKEN,        // tusken.obj - tusken raider (ghemuit, cu pusca)
	RODIAN,        // rodian.obj - rodian
	TWILEK_F,      // twilek_f.obj - twi'lek femeie
	TWILEK_M,      // twilek_m.obj - twi'lek barbat
	EOPIE,         // eopie.obj - eopie (animal de povara)
	DEWBACK,       // dewback.obj - dewback (soparla de calarit)
	DROID,         // droid.obj - droid de ferma
	X34,           // x34.obj - landspeeder X-34
	SPEEDER,       // speeder.obj - speeder bike imperial
	ATST,          // atst.obj - AT-ST imperial
	TRANSPORT,     // transport.obj - transport de trupe imperial
	RODIAN_SEZAND,  // rodian_sezand.obj - rodian asezat (cantina)
	TWILEK_F_SEZAND, // twilek_f_sezand.obj - twi'lek femeie asezata (cantina)
	TWILEK_M_SEZAND, // twilek_m_sezand.obj - twi'lek barbat asezat (cantina)
	NR_TIPURI_OBIECTE
};

struct Plasare { TipObiect tip; float x, y, z, unghi; };

// ---- satul: case, turnuri, arcade la intrari, tarabe si corturi in piete, vaporatoare ----
static const Plasare cladiriSat[] = {
	{ ARCADA,         505.00f,   -0.83f,  -330.00f,    90.0f },
	{ ARCADA,        1190.00f,    2.37f,  -330.00f,    90.0f },
	{ ARCADA,         850.00f,    1.60f,   -30.00f,     0.0f },
	{ ARCADA,         850.00f,    3.29f,  -905.00f,     0.0f },
	{ TARABA,         851.12f,    2.76f,  -300.26f,  -177.8f },
	{ TARABA,         873.40f,    1.48f,  -311.61f,  -128.2f },
	{ CORT,           879.66f,    1.38f,  -332.46f,   -85.3f },
	{ LAZI,           872.70f,    1.50f,  -349.24f,   -49.7f },
	{ TARABA,         851.78f,    2.53f,  -359.71f,    -3.4f },
	{ TARABA,         826.74f,    3.10f,  -348.56f,    51.4f },
	{ CORT,           820.57f,    3.74f,  -334.40f,    81.5f },
	{ LAZI,           831.08f,    3.24f,  -307.03f,   140.5f },
	{ REZERVOR,       853.56f,    2.21f,  -330.38f,     0.0f },
	{ TARABA,         638.90f,    1.46f,  -601.43f,   176.6f },
	{ TARABA,         657.27f,    1.59f,  -613.09f,  -111.8f },
	{ CORT,           652.01f,    1.60f,  -634.20f,   -40.2f },
	{ LAZI,           629.32f,    1.36f,  -635.23f,    35.1f },
	{ TARABA,         622.32f,    0.99f,  -614.23f,   108.1f },
	{ REZERVOR,       640.64f,    1.54f,  -614.05f,     0.0f },
	{ TARABA,        1061.63f,    4.17f,  -601.47f,  -175.0f },
	{ TARABA,        1077.89f,    5.15f,  -614.90f,  -105.9f },
	{ CORT,          1068.62f,    5.57f,  -636.48f,   -27.6f },
	{ LAZI,          1050.39f,    4.65f,  -635.93f,    31.1f },
	{ TARABA,        1041.82f,    3.81f,  -616.08f,   102.2f },
	{ REZERVOR,      1061.35f,    4.95f,  -625.47f,     0.0f },
	{ TARABA,         637.76f,   10.64f,  -104.04f,   172.0f },
	{ TARABA,         655.35f,   11.53f,  -115.09f,  -107.7f },
	{ CORT,           649.61f,   11.15f,  -132.94f,   -36.6f },
	{ LAZI,           628.97f,    9.23f,  -131.76f,    43.2f },
	{ TARABA,         624.87f,    9.44f,  -114.43f,   110.2f },
	{ REZERVOR,       640.17f,   11.00f,  -120.04f,     0.0f },
	{ TARABA,        1058.78f,    8.76f,  -103.93f,   175.7f },
	{ TARABA,        1074.44f,    9.45f,  -112.83f,  -116.4f },
	{ CORT,          1070.64f,    8.96f,  -132.11f,   -41.3f },
	{ LAZI,          1049.79f,    7.27f,  -132.47f,    39.3f },
	{ TARABA,        1044.28f,    7.10f,  -116.41f,   102.9f },
	{ REZERVOR,      1058.43f,    8.21f,  -125.96f,     0.0f },
	{ TURN,           947.80f,    0.84f,  -247.41f,   175.1f },
	{ TURN,          1132.74f,   -0.38f,  -402.25f,    -4.3f },
	{ HALA,           787.67f,    1.96f,  -699.46f,    84.5f },
	{ HALA,          1113.35f,    0.17f,  -494.04f,   -89.4f },
	{ HALA,           725.51f,   10.58f,  -238.81f,   -95.7f },
	{ MARE,           760.53f,    1.73f,  -887.68f,    -4.5f },
	{ MARE,           799.75f,    5.26f,  -443.63f,    94.5f },
	{ MARE,           740.95f,    7.68f,  -383.74f,     2.2f },
	{ CILINDRU,       605.74f,    8.97f,   -74.92f,    84.1f },
	{ CILINDRU,      1027.08f,    4.85f,  -185.53f,    85.6f },
	{ CILINDRU,       793.23f,    5.93f,  -181.27f,    84.2f },
	{ CILINDRU,       742.24f,   10.10f,   -61.69f,  -179.1f },
	{ CASA3,         1019.94f,    1.17f,  -392.41f,    89.1f },
	{ CASA3,         1165.66f,   10.92f,  -689.10f,     3.7f },
	{ CASA3,          940.74f,    2.41f,   -40.60f,   178.0f },
	{ CASA3,          535.49f,    2.50f,  -723.38f,   153.6f },
	{ CASA3,          944.66f,    2.05f,  -749.50f,   174.7f },
	{ CASA2,          876.88f,    3.38f,  -184.57f,   -88.7f },
	{ COLIBA,         590.40f,    5.11f,  -224.83f,    86.4f },
	{ CASA2,          613.06f,    3.30f,  -890.97f,    86.6f },
	{ CASA1A,         894.60f,    1.46f,   -64.68f,   -93.0f },
	{ CASA2,          766.41f,    1.60f,  -794.65f,  -176.0f },
	{ CASA1B,         763.80f,    1.60f,  -580.45f,   176.6f },
	{ CASA1B,         557.07f,    3.43f,  -237.54f,    87.6f },
	{ CASA1A,        1030.22f,    6.47f,  -743.25f,    90.4f },
	{ CASA1A,        1090.12f,    8.04f,  -215.60f,   -88.3f },
	{ CASA1A,        1004.91f,   -2.32f,  -514.68f,    89.0f },
	{ CASA1B,         523.34f,    2.78f,  -155.11f,    -1.3f },
	{ CASA1A,         883.62f,    1.71f,  -265.52f,   -86.0f },
	{ CASA1B,         581.73f,    2.05f,  -755.87f,    89.4f },
	{ CASA1B,         968.91f,    1.69f,  -675.72f,    -2.6f },
	{ COLIBA,         665.59f,    3.77f,  -496.44f,   -86.9f },
	{ CASA2,         1094.79f,    5.15f,  -301.67f,   177.6f },
	{ CASA1B,        1155.65f,   15.02f,  -775.38f,   -94.9f },
	{ COLIBA,         790.56f,    7.00f,  -292.09f,   178.0f },
	{ CASA2,         1038.42f,   11.75f,  -856.22f,    84.2f },
	{ CASA2,         1004.31f,   -3.14f,  -444.03f,    85.0f },
	{ COLIBA,         893.95f,    1.82f,  -412.70f,   -95.5f },
	{ CASA2,          818.00f,    5.12f,  -239.74f,    90.6f },
	{ CASA1B,        1021.00f,    1.98f,  -572.61f,    93.1f },
	{ CASA2,          766.67f,    8.19f,  -154.74f,    -0.6f },
	{ CASA1A,         999.02f,    9.68f,  -884.05f,     4.3f },
	{ CASA1A,         974.37f,   -1.43f,  -389.76f,    -3.8f },
	{ CASA1A,         704.85f,    1.60f,  -651.37f,     6.0f },
	{ CASA1A,         746.79f,    1.80f,  -512.36f,    34.7f },
	{ CASA1A,        1122.35f,    5.54f,  -575.58f,  -175.4f },
	{ CASA1B,         820.65f,    1.60f,  -578.98f,    86.4f },
	{ CASA2,          811.64f,    1.60f,  -858.79f,    -3.0f },
	{ CASA2,          950.35f,    1.04f,  -576.04f,   177.1f },
	{ CASA2,          959.47f,   -0.73f,  -356.18f,     3.0f },
	{ CASA2,          614.05f,    1.31f,  -672.32f,    86.2f },
	{ CASA1A,         931.99f,   -0.30f,  -549.32f,  -176.2f },
	{ CASA2,          967.83f,    7.85f,  -870.50f,     1.2f },
	{ CASA2,          513.06f,    1.07f,  -263.29f,   179.1f },
	{ COLIBA,         712.74f,    2.25f,  -512.24f,   -92.7f },
	{ COLIBA,        1129.01f,    4.98f,  -302.58f,   178.8f },
	{ COLIBA,         524.65f,   -0.25f,  -419.93f,    -5.0f },
	{ CASA2,         1103.65f,    7.21f,  -651.35f,     1.6f },
	{ CASA1B,        1011.57f,    3.15f,  -664.18f,     4.3f },
	{ CASA1B,         691.09f,    6.34f,  -399.98f,   -95.1f },
	{ CASA2,          551.25f,    0.96f,  -676.57f,    -0.4f },
	{ CASA1A,         817.21f,    2.81f,   -43.30f,    84.5f },
	{ CASA1B,         885.33f,    1.60f,  -736.67f,   -90.1f },
	{ CASA2,          594.56f,    1.73f,  -424.55f,    88.8f },
	{ CASA1B,         689.03f,    1.60f,  -579.95f,  -177.8f },
	{ CASA1B,         619.90f,    2.10f,  -476.67f,    92.9f },
	{ CASA1A,         806.38f,    1.60f,  -787.98f,    95.8f },
	{ CASA2,         1025.51f,    7.72f,  -810.29f,   177.7f },
	{ CASA2,          613.62f,    2.23f,  -504.82f,    90.1f },
	{ CASA1A,         615.78f,    1.73f,  -789.79f,    84.6f },
	{ CASA2,          679.09f,    1.66f,  -550.91f,   -91.1f },
	{ CASA1A,        1120.99f,   12.00f,   -88.74f,  -177.2f },
	{ CASA1A,         677.18f,    1.60f,  -789.43f,   -88.8f },
	{ COLIBA,         987.04f,    3.69f,  -799.03f,   175.2f },
	{ CASA1B,         523.12f,    2.37f,   -88.61f,   174.8f },
	{ CASA1B,         898.01f,    0.96f,  -502.09f,   -87.2f },
	{ CASA2,          597.87f,    3.78f,  -860.07f,     0.8f },
	{ CASA1A,         663.64f,    1.60f,  -664.88f,   -86.9f },
	{ CASA1B,         523.85f,    1.57f,  -551.11f,   177.0f },
	{ CASA1A,        1178.81f,   13.24f,  -732.87f,  -102.0f },
	{ CASA1B,        1165.05f,   14.19f,  -876.89f,    38.9f },
	{ COLIBA,         671.51f,    9.99f,   -50.33f,   -88.4f },
	{ CASA2,          560.58f,    4.59f,  -198.66f,     0.6f },
	{ CASA2,          985.15f,    2.81f,  -184.07f,    -0.6f },
	{ CASA1B,         532.12f,    4.23f,   -23.62f,   174.7f },
	{ COLIBA,         606.20f,    2.18f,  -548.26f,    91.5f },
	{ CASA1A,         877.33f,    1.93f,  -863.75f,   -88.1f },
	{ CASA1B,         878.05f,    1.60f,  -571.67f,   -92.4f },
	{ COLIBA,        1173.58f,   12.79f,   -32.30f,  -176.3f },
	{ COLIBA,         566.05f,    5.33f,  -791.85f,   174.3f },
	{ CASA1B,         893.47f,    1.60f,  -791.03f,   -88.4f },
	{ CASA1A,        1036.51f,    5.54f,  -256.87f,    95.9f },
	{ COLIBA,         786.55f,    7.34f,   -73.12f,   174.4f },
	{ COLIBA,         921.55f,    1.98f,  -174.87f,    -2.1f },
	{ COLIBA,        1172.49f,   14.78f,  -808.05f,    52.4f },
	{ CASA1B,        1099.79f,   14.38f,  -861.90f,     5.8f },
	{ COLIBA,         785.67f,    5.55f,  -362.84f,     2.5f },
	{ CASA2,          948.17f,    2.20f,   -91.17f,   175.9f },
	{ COLIBA,         560.83f,    1.11f,  -455.31f,    88.8f },
	{ CASA1A,         558.71f,    1.43f,  -274.30f,  -175.2f },
	{ CASA2,         1141.94f,   13.08f,   -44.05f,  -175.6f },
	{ CASA1B,        1128.25f,   14.76f,  -804.10f,   174.6f },
	{ CASA2,          981.18f,    0.30f,  -561.85f,   179.6f },
	{ CASA1B,         789.18f,    1.60f,  -585.91f,   177.4f },
	{ COLIBA,         705.28f,   10.71f,  -161.75f,    -1.9f },
	{ CASA2,          684.88f,    5.18f,  -457.21f,   -93.6f },
	{ CASA2,         1188.96f,    9.69f,  -248.51f,   176.7f },
	{ COLIBA,         744.40f,    1.59f,  -548.57f,  -179.6f },
	{ CASA2,          523.13f,    0.84f,  -647.17f,     5.1f },
	{ CASA2,          548.62f,    0.06f,  -585.59f,  -178.1f },
	{ CASA1A,        1100.85f,    8.91f,  -173.36f,   -95.7f },
	{ COLIBA,        1169.43f,   13.56f,   -67.48f,  -177.2f },
	{ CASA2,         1127.53f,   11.07f,  -145.61f,     0.7f },
	{ CASA1A,         784.46f,    1.69f,  -511.15f,    88.6f },
	{ CASA2,         1026.50f,    5.06f,  -150.85f,     2.0f },
	{ CASA2,          958.58f,   -2.23f,  -436.81f,   -88.8f },
	{ CASA2,          761.55f,    1.60f,  -764.50f,  -176.6f },
	{ CASA2,         1087.79f,   10.64f,  -738.19f,   -94.1f },
	{ CASA2,         1117.21f,   11.48f,  -733.81f,   -85.9f },
	{ CASA1A,        1180.56f,   13.65f,  -147.63f,    -0.6f },
	{ COLIBA,         912.69f,    1.59f,  -664.22f,    -1.1f },
	{ COLIBA,         572.10f,    0.91f,  -560.36f,  -174.7f },
	{ COLIBA,         704.33f,    1.59f,  -756.84f,   -85.4f },
	{ CASA2,          558.47f,    1.31f,  -519.96f,    93.3f },
	{ CASA1B,         731.88f,    7.04f,  -436.39f,   -89.6f },
	{ CASA1A,         587.99f,    5.47f,  -176.49f,    92.6f },
	{ CASA1B,        1027.37f,   -2.17f,  -492.16f,    89.1f },
	{ CASA2,         1020.02f,    5.79f,   -89.86f,  -178.8f },
	{ CASA2,         1146.65f,   14.70f,  -855.45f,    -0.4f },
	{ CASA2,         1115.63f,    9.28f,  -689.85f,   -88.4f },
	{ CASA2,          544.75f,    1.26f,  -491.68f,    91.8f },
	{ CASA2,          919.16f,    0.51f,  -458.89f,   -92.3f },
	{ CASA1A,         992.16f,    3.15f,  -218.59f,    86.6f },
	{ CASA1A,         663.76f,    1.60f,  -750.34f,   -85.8f },
	{ CASA2,          513.31f,    9.89f,  -852.41f,    60.1f },
	{ CASA1B,        1084.57f,    0.73f,  -394.72f,   -89.6f },
	{ CASA2,         1100.07f,    7.59f,  -269.85f,   -90.7f },
	{ CASA2,         1149.31f,    8.50f,  -268.46f,   178.1f },
	{ COLIBA,        1088.24f,    3.32f,  -567.82f,   -85.2f },
	{ CASA1B,         961.39f,    2.16f,  -166.68f,     2.8f },
	{ CASA2,          587.34f,    8.14f,   -25.27f,    85.7f },
	{ CASA1B,        1088.29f,   -1.08f,  -432.00f,   -91.6f },
	{ CASA1A,         921.96f,    4.02f,  -870.34f,     4.9f },
	{ CASA2,          735.60f,   10.01f,  -144.38f,     2.4f },
	{ CASA2,          550.55f,    7.48f,  -839.46f,    91.3f },
	{ CASA2,          546.25f,    8.53f,  -902.77f,    88.1f },
	{ CASA2,          694.96f,    2.06f,  -897.84f,   -87.6f },
	{ LAZI,          1088.42f,   12.63f,  -777.03f,   -94.7f },
	{ VAPORATOR,      917.29f,    1.64f,   -72.04f,   -10.2f },
	{ VAPORATOR,     1143.60f,    6.90f,  -584.55f,   134.8f },
	{ LAZI,           896.54f,    1.59f,  -715.83f,   -83.7f },
	{ VAPORATOR,      686.66f,    1.60f,  -680.94f,     5.6f },
	{ VAPORATOR,      949.28f,    2.17f,  -790.78f,   -32.7f },
	{ LAZI,          1124.77f,    9.48f,  -208.49f,  -136.5f },
	{ VAPORATOR,      974.71f,    2.81f,  -771.02f,   -10.1f },
	{ VAPORATOR,      968.08f,    2.51f,  -148.60f,   -34.0f },
	{ LAZI,           612.59f,    4.88f,  -244.73f,    69.9f },
	{ VAPORATOR,      521.13f,    3.11f,  -211.34f,   -58.4f },
	{ VAPORATOR,     1005.21f,    3.29f,  -688.96f,  -157.0f },
	{ LAZI,          1090.94f,   11.01f,   -63.58f,  -114.8f },
	{ VAPORATOR,      507.40f,    2.41f,   -49.69f,   129.5f },
	{ VAPORATOR,      915.98f,    1.84f,  -100.67f,   -92.4f },
	{ LAZI,          1029.61f,   11.79f,  -896.46f,  -139.4f },
	{ VAPORATOR,      998.04f,    4.88f,   -66.20f,    46.2f },
	{ VAPORATOR,      940.21f,   -1.04f,  -528.47f,    73.8f },
	{ LAZI,           985.98f,   -2.64f,  -429.09f,   -86.4f },
	{ VAPORATOR,      935.48f,    1.60f,  -676.98f,   114.1f },
	{ VAPORATOR,      891.67f,    1.60f,  -754.30f,    39.4f },
	{ LAZI,           821.53f,    4.48f,  -407.83f,   151.7f },
	{ VAPORATOR,     1041.78f,   -0.82f,  -418.75f,   143.8f },
	{ VAPORATOR,      765.39f,    1.61f,  -534.46f,   -35.2f },
	{ LAZI,          1154.64f,    1.77f,  -351.00f,   111.8f },
	{ VAPORATOR,     1033.63f,    7.70f,   -56.66f,  -155.9f },
	{ VAPORATOR,      768.90f,    9.70f,   -60.35f,   -12.8f },
	{ LAZI,          1177.74f,    6.69f,  -558.10f,   -90.9f },
	{ CANTINA,        530.00f,   -1.03f,  -372.61f,     0.0f },
};
const int NR_CLADIRI_SAT = sizeof(cladiriSat) / sizeof(cladiriSat[0]);

// ---- locuitorii satului: pietoni, grupuri de jawa, clientii cantinei, animale, tuskeni pe dune ----
static const Plasare locuitoriSat[] = {
	{ JAWA,           840.36f,    3.87f,  -339.60f,  -161.2f },
	{ JAWA,           837.03f,    4.09f,  -342.87f,   161.0f },
	{ JAWA,           797.86f,    2.38f,  -611.82f,     3.2f },
	{ JAWA,           801.26f,    2.38f,  -613.67f,    37.0f },
	{ JAWA,           622.84f,    2.31f,  -598.91f,   124.3f },
	{ JAWA,           619.49f,    2.30f,  -599.18f,   111.6f },
	{ JAWA,           642.47f,    5.97f,  -351.46f,    95.7f },
	{ JAWA,           644.92f,    6.19f,  -347.07f,    85.3f },
	{ JAWA,           639.51f,    5.70f,  -350.21f,   100.2f },
	{ JAWA,          1038.86f,    5.56f,  -634.09f,  -127.1f },
	{ JAWA,          1037.76f,    5.49f,  -628.75f,  -114.3f },
	{ JAWA,           845.77f,    3.15f,  -872.70f,  -169.1f },
	{ JAWA,           657.88f,   12.85f,  -134.10f,   167.4f },
	{ JAWA,           660.50f,   13.00f,  -129.22f,  -165.1f },
	{ JAWA,           923.87f,    2.38f,  -618.44f,   -35.3f },
	{ JAWA,           919.61f,    2.38f,  -618.63f,   -59.9f },
	{ RODIAN,         574.18f,    2.68f,  -323.73f,  -110.3f },
	{ RODIAN,         848.56f,    6.40f,  -449.93f,  -168.1f },
	{ RODIAN,         829.92f,    5.91f,  -116.06f,   100.3f },
	{ RODIAN,         735.92f,    2.38f,  -826.91f,  -104.1f },
	{ RODIAN,         602.43f,    1.45f,  -617.14f,   108.6f },
	{ RODIAN,         992.43f,    2.59f,  -324.75f,   -68.9f },
	{ RODIAN,        1179.39f,   14.96f,  -115.87f,  -112.3f },
	{ RODIAN,         623.34f,    4.55f,  -330.15f,   -66.7f },
	{ RODIAN,         837.63f,    4.44f,  -318.41f,   -41.1f },
	{ RODIAN,         631.23f,    2.40f,  -622.20f,   -89.4f },
	{ RODIAN,        1071.13f,    6.61f,  -623.02f,    97.5f },
	{ RODIAN,         642.40f,   12.24f,  -129.26f,  -179.1f },
	{ RODIAN,        1070.43f,   10.86f,  -126.21f,   102.2f },
	{ RODIAN,         543.39f,    1.44f,  -341.67f,   158.7f },
	{ TWILEK_F,       777.29f,    2.38f,  -828.85f,   -81.5f },
	{ TWILEK_F,       875.37f,    2.38f,  -616.05f,    66.0f },
	{ TWILEK_F,       828.33f,    4.88f,  -321.23f,   -77.8f },
	{ TWILEK_F,       846.73f,    5.16f,  -481.23f,     3.6f },
	{ TWILEK_F,       965.74f,    2.91f,  -622.41f,   111.6f },
	{ TWILEK_F,      1155.85f,   14.62f,  -125.39f,    98.4f },
	{ TWILEK_F,       862.40f,    3.13f,  -336.78f,   -68.1f },
	{ TWILEK_F,       848.03f,    3.94f,  -312.78f,    10.2f },
	{ TWILEK_F,       869.08f,    2.84f,  -339.93f,   111.2f },
	{ TWILEK_F,       631.87f,    2.44f,  -626.06f,  -121.8f },
	{ TWILEK_F,      1049.90f,    5.79f,  -623.85f,  -116.1f },
	{ TWILEK_F,       648.33f,   12.64f,  -123.46f,   131.5f },
	{ TWILEK_F,      1066.74f,   10.58f,  -124.24f,   102.2f },
	{ TWILEK_F,       537.43f,    1.29f,  -341.56f,   157.4f },
	{ TWILEK_M,       611.98f,   10.13f,  -120.81f,   -86.8f },
	{ TWILEK_M,       964.62f,    3.77f,  -114.58f,   -87.6f },
	{ TWILEK_M,       633.19f,    4.09f,  -482.80f,  -162.1f },
	{ TWILEK_M,      1090.48f,    5.13f,  -322.17f,  -108.2f },
	{ TWILEK_M,       655.28f,    2.52f,  -830.16f,   -79.0f },
	{ TWILEK_M,       844.01f,    4.42f,  -116.95f,   163.4f },
	{ TWILEK_M,      1058.77f,   10.76f,  -734.75f,  -168.1f },
	{ TWILEK_M,       988.17f,    4.78f,  -119.83f,    86.7f },
	{ TWILEK_M,       854.11f,    3.60f,  -347.12f,   150.4f },
	{ TWILEK_M,       640.32f,    2.50f,  -631.28f,   164.7f },
	{ TWILEK_M,      1051.63f,    5.59f,  -613.98f,   -35.1f },
	{ TWILEK_M,       645.20f,   12.46f,  -111.25f,    46.6f },
	{ TWILEK_M,      1064.09f,   10.74f,  -112.57f,    11.0f },
	{ TWILEK_M,       532.47f,    1.13f,  -340.25f,  -156.4f },
	{ EOPIE,          579.74f,    2.84f,  -328.50f,   -90.0f },
	{ EOPIE,         1060.91f,    3.33f,  -349.81f,  -180.0f },
	{ EOPIE,         1059.75f,   -0.74f,  -446.39f,  -180.0f },
	{ EOPIE,          843.49f,    5.58f,  -174.78f,     0.0f },
	{ EOPIE,          847.31f,    6.27f,  -460.93f,     0.0f },
	{ EOPIE,          813.89f,    2.38f,  -825.20f,    90.0f },
	{ EOPIE,          638.91f,    2.83f,  -575.50f,     0.0f },
	{ EOPIE,          841.05f,    3.64f,   -64.07f,  -180.0f },
	{ DEWBACK,       1055.13f,    8.04f,  -215.81f,  -180.0f },
	{ DEWBACK,        860.25f,    5.00f,  -239.99f,     0.0f },
	{ DEWBACK,        845.69f,    2.38f,  -716.48f,     0.0f },
	{ DEWBACK,        841.00f,    2.41f,  -534.76f,     0.0f },
	{ DEWBACK,        518.42f,    2.56f,  -615.09f,   -90.0f },
	{ DEWBACK,        859.86f,    5.26f,  -222.49f,  -180.0f },
	{ DEWBACK,        847.95f,    2.38f,  -682.07f,     0.0f },
};
const int NR_LOCUITORI_SAT = sizeof(locuitoriSat) / sizeof(locuitoriSat[0]);

// ---- catunele din desert ----
static const Plasare catune[] = {
	{ CASA1A,        2312.78f,   -0.30f,  -402.09f,   173.7f },
	{ CILINDRU,      2296.25f,   -0.30f,  -358.40f,   105.1f },
	{ CASA1A,        2234.28f,   -0.30f,  -422.29f,     2.4f },
	{ CASA1B,        2360.00f,   -0.30f,  -362.61f,   117.7f },
	{ CASA1A,        2325.25f,   -0.30f,  -288.29f,  -133.2f },
	{ CASA3,         2238.86f,   -0.30f,  -325.79f,   126.2f },
	{ CASA1B,        2254.67f,   -0.30f,  -283.48f,   -26.5f },
	{ CILINDRU,      2360.40f,   -0.30f,  -416.07f,  -116.3f },
	{ VAPORATOR,     2382.35f,   -0.30f,  -314.66f,   -10.1f },
	{ VAPORATOR,     2206.41f,   -0.30f,  -363.64f,    30.5f },
	{ CASA2,         2133.39f,   -0.30f, -1715.17f,   101.6f },
	{ CASA3,         1981.46f,   -0.30f, -1725.04f,   126.1f },
	{ CASA1B,        2049.40f,   -0.30f, -1757.43f,    -7.6f },
	{ CILINDRU,      2007.75f,   -0.30f, -1788.31f,  -110.0f },
	{ COLIBA,        2049.56f,   -0.30f, -1816.16f,    67.7f },
	{ CASA2,         2049.23f,   -0.30f, -1685.20f,   -73.0f },
	{ VAPORATOR,     2103.26f,   -0.30f, -1763.04f,     6.3f },
	{ VAPORATOR,     2114.17f,   -0.30f, -1815.05f,   -74.3f },
	{ VAPORATOR,     2096.94f,   -0.30f, -1673.77f,   147.9f },
	{ CASA1A,        2144.19f,   -0.30f,  1161.50f,   169.5f },
	{ CASA2,         2105.20f,   -0.30f,  1205.13f,    91.6f },
	{ CASA1B,        2130.68f,   -0.30f,  1066.55f,    91.0f },
	{ CILINDRU,      2194.28f,   -0.30f,  1093.84f,   -17.2f },
	{ CASA3,         2062.03f,   -0.30f,  1167.24f,    40.1f },
	{ CILINDRU,      2194.89f,   -0.30f,  1160.15f,   -94.7f },
	{ CASA1B,        2231.15f,   -0.30f,  1196.06f,   120.6f },
	{ VAPORATOR,     2085.29f,   -0.30f,  1103.36f,    61.4f },
	{ VAPORATOR,     2186.10f,   -0.30f,  1228.96f,  -141.0f },
	{ VAPORATOR,     2140.10f,   -0.30f,  1244.42f,  -107.6f },
	{ COLIBA,         521.25f,   -0.30f, -2264.35f,    95.7f },
	{ CASA3,          454.29f,   -0.30f, -2217.82f,   -94.1f },
	{ COLIBA,         587.91f,   -0.30f, -2269.23f,    67.8f },
	{ CASA3,          471.96f,   -0.30f, -2268.38f,  -145.6f },
	{ CASA3,          528.44f,   -0.30f, -2328.37f,   -69.0f },
	{ CASA1A,         545.72f,   -0.30f, -2201.91f,  -134.3f },
	{ VAPORATOR,      468.45f,   -0.30f, -2336.76f,  -111.8f },
	{ VAPORATOR,      465.32f,   -0.30f, -2169.09f,  -106.0f },
	{ VAPORATOR,      427.39f,   -0.30f, -2297.92f,   -23.4f },
	{ COLIBA,         356.79f,   -0.30f,  2190.09f,   156.3f },
	{ CASA3,          306.03f,   -0.30f,  2212.44f,   112.2f },
	{ CASA1A,         421.86f,   -0.30f,  2166.43f,  -131.2f },
	{ CILINDRU,       398.75f,   -0.30f,  2272.43f,   -19.3f },
	{ COLIBA,         377.04f,   -0.30f,  2131.05f,     2.8f },
	{ CASA1B,         259.65f,   -0.30f,  2204.70f,   -54.2f },
	{ VAPORATOR,      308.22f,   -0.30f,  2275.78f,  -171.8f },
	{ VAPORATOR,      411.36f,   -0.30f,  2221.00f,   -24.0f },
	{ VAPORATOR,      310.96f,   -0.30f,  2146.87f,   158.3f },
	{ CASA2,        -1627.77f,   -0.30f, -1949.63f,   135.4f },
	{ COLIBA,       -1694.68f,   -0.30f, -1812.01f,   167.2f },
	{ COLIBA,       -1688.79f,   -0.30f, -1885.21f,   -69.6f },
	{ COLIBA,       -1725.99f,   -0.30f, -1950.97f,   -47.4f },
	{ COLIBA,       -1619.86f,   -0.30f, -1897.31f,  -161.9f },
	{ VAPORATOR,    -1629.62f,   -0.30f, -1842.69f,  -115.2f },
	{ VAPORATOR,    -1788.07f,   -0.30f, -1876.83f,    13.1f },
	{ VAPORATOR,    -1679.12f,   -0.30f, -1989.21f,     8.2f },
	{ CASA1A,       -1831.20f,   -0.30f,  1714.01f,   -43.9f },
	{ CILINDRU,     -1781.03f,   -0.30f,  1721.57f,   -52.4f },
	{ CASA3,        -1785.62f,   -0.30f,  1665.88f,  -120.2f },
	{ CASA3,        -1860.28f,   -0.30f,  1668.27f,     0.7f },
	{ CASA2,        -1725.39f,   -0.30f,  1746.64f,    13.8f },
	{ VAPORATOR,    -1856.83f,   -0.30f,  1767.75f,  -144.6f },
	{ VAPORATOR,    -1820.95f,   -0.30f,  1620.30f,   111.5f },
	{ VAPORATOR,    -1751.06f,   -0.30f,  1621.08f,  -130.9f },
};
const int NR_CATUNE = sizeof(catune) / sizeof(catune[0]);

// ---- desertul: ferme de umezeala, casa Lars, tabara de tuskeni, sandcrawler-ul, faleze, pietre, stalpi electrici ----
static const Plasare desert[] = {
	{ CORT,          -232.04f,   -0.36f,   661.18f,   -93.8f },
	{ CORT,          -247.42f,   -0.09f,   677.81f,  -171.8f },
	{ CORT,          -264.46f,   -0.35f,   670.72f,   126.5f },
	{ CORT,          -265.56f,   -0.39f,   650.96f,    59.8f },
	{ CORT,          -245.71f,   -0.35f,   642.52f,   -13.8f },
	{ LAZI,           282.14f,   -0.40f, -1362.04f,  -161.7f },
	{ LAZI,           791.65f,   -0.40f, -1369.86f,    62.2f },
	{ LAZI,           -94.86f,   -0.40f, -1366.65f,  -141.5f },
	{ LAZI,          1370.86f,   -0.40f, -1319.63f,   104.3f },
	{ LAZI,          1605.61f,   -0.40f,  -590.62f,  -153.0f },
	{ LAZI,          1618.13f,   -0.40f,  -120.41f,    -4.9f },
	{ LAZI,          1655.45f,   -0.40f,   329.16f,  -175.8f },
	{ LAZI,          1587.32f,   -0.40f,  1257.33f,   127.0f },
	{ LAZI,           481.88f,   -0.40f,  1336.64f,   175.9f },
	{ LAZI,         -1065.06f,   -0.40f,   284.60f,   -57.2f },
	{ LAZI,         -1067.12f,   -0.40f,  -613.08f,    -2.3f },
	{ LAZI,          -317.11f,   -0.40f,  1311.92f,    95.5f },
	{ LAZI,          -247.00f,   -0.38f,   658.00f,    30.0f },
	{ REZERVOR,       797.33f,   -0.40f, -1372.65f,     0.0f },
	{ REZERVOR,       -92.75f,   -0.40f, -1360.69f,     0.0f },
	{ REZERVOR,      1372.79f,   -0.40f, -1325.65f,     0.0f },
	{ REZERVOR,       484.98f,   -0.40f,  1342.16f,     0.0f },
	{ REZERVOR,     -1069.84f,   -0.40f,   288.75f,     0.0f },
	{ REZERVOR,     -1071.25f,   -0.40f,  -608.28f,     0.0f },
	{ REZERVOR,      -313.57f,   -0.40f,  1306.67f,     0.0f },
	{ VAPORATOR,      294.41f,   -0.40f, -1400.37f,   138.9f },
	{ VAPORATOR,      274.45f,   -0.40f, -1385.03f,     5.5f },
	{ VAPORATOR,      259.48f,   -0.40f, -1374.89f,    -0.8f },
	{ VAPORATOR,      236.97f,   -0.40f, -1363.70f,  -140.6f },
	{ VAPORATOR,      264.08f,   -0.40f, -1325.08f,   -28.9f },
	{ VAPORATOR,      349.89f,   -0.40f, -1358.05f,   129.0f },
	{ VAPORATOR,      273.05f,   -0.40f, -1306.15f,  -156.3f },
	{ VAPORATOR,      343.41f,   -0.40f, -1325.15f,   100.5f },
	{ VAPORATOR,      323.92f,   -0.40f, -1313.21f,  -164.8f },
	{ VAPORATOR,      287.68f,   -0.14f, -1291.91f,    61.7f },
	{ VAPORATOR,      797.76f,   -0.39f, -1288.89f,  -132.6f },
	{ VAPORATOR,      815.08f,   -0.40f, -1300.80f,   162.8f },
	{ VAPORATOR,      831.35f,   -0.40f, -1319.91f,   -97.1f },
	{ VAPORATOR,      847.39f,   -0.40f, -1332.78f,  -175.1f },
	{ VAPORATOR,      782.62f,   -0.40f, -1300.78f,  -157.6f },
	{ VAPORATOR,      847.43f,   -0.40f, -1362.42f,   -34.5f },
	{ VAPORATOR,      771.23f,   -0.40f, -1319.61f,   164.0f },
	{ VAPORATOR,      829.82f,   -0.40f, -1382.81f,    56.7f },
	{ VAPORATOR,      751.04f,   -0.40f, -1336.29f,  -121.8f },
	{ VAPORATOR,      818.54f,   -0.40f, -1396.28f,   170.6f },
	{ VAPORATOR,      737.33f,   -0.40f, -1353.57f,    48.2f },
	{ VAPORATOR,      754.03f,   -0.40f, -1367.95f,    57.9f },
	{ VAPORATOR,      767.22f,   -0.40f, -1379.63f,  -173.0f },
	{ VAPORATOR,      784.01f,   -0.40f, -1395.56f,   131.5f },
	{ VAPORATOR,      802.63f,   -0.40f, -1413.06f,  -107.3f },
	{ VAPORATOR,     -119.78f,   -0.40f, -1416.47f,   129.3f },
	{ VAPORATOR,     -120.18f,   -0.40f, -1395.70f,   162.6f },
	{ VAPORATOR,     -121.21f,   -0.40f, -1351.44f,   -38.8f },
	{ VAPORATOR,     -120.19f,   -0.40f, -1329.97f,    93.6f },
	{ VAPORATOR,     -100.71f,   -0.40f, -1415.80f,  -171.7f },
	{ VAPORATOR,      -98.69f,   -0.40f, -1332.79f,   -42.4f },
	{ VAPORATOR,      -74.71f,   -0.40f, -1417.84f,   -24.7f },
	{ VAPORATOR,      -73.65f,   -0.40f, -1333.13f,    82.6f },
	{ VAPORATOR,      -34.46f,   -0.40f, -1417.27f,  -135.7f },
	{ VAPORATOR,      -32.78f,   -0.40f, -1396.32f,   -36.6f },
	{ VAPORATOR,      -33.51f,   -0.40f, -1376.06f,    -9.7f },
	{ VAPORATOR,      -28.83f,   -0.40f, -1354.50f,   -45.1f },
	{ VAPORATOR,      -31.64f,   -0.40f, -1332.75f,   150.7f },
	{ VAPORATOR,     1361.26f,   -0.38f, -1261.26f,    63.4f },
	{ VAPORATOR,     1373.68f,   -0.40f, -1279.54f,    14.3f },
	{ VAPORATOR,     1410.27f,   -0.40f, -1334.70f,    38.5f },
	{ VAPORATOR,     1341.69f,   -0.40f, -1276.66f,   136.7f },
	{ VAPORATOR,     1394.77f,   -0.40f, -1343.98f,    50.5f },
	{ VAPORATOR,     1324.85f,   -0.40f, -1288.37f,   -48.7f },
	{ VAPORATOR,     1376.78f,   -0.40f, -1360.41f,   -22.6f },
	{ VAPORATOR,     1308.16f,   -0.40f, -1300.55f,   -81.8f },
	{ VAPORATOR,     1355.17f,   -0.40f, -1373.70f,   -80.6f },
	{ VAPORATOR,     1287.07f,   -0.40f, -1315.29f,   111.2f },
	{ VAPORATOR,     1300.12f,   -0.40f, -1333.32f,   -15.1f },
	{ VAPORATOR,     1315.29f,   -0.40f, -1351.44f,    46.7f },
	{ VAPORATOR,     1330.36f,   -0.40f, -1369.06f,    18.9f },
	{ VAPORATOR,     1338.22f,   -0.40f, -1385.96f,    43.0f },
	{ VAPORATOR,     1578.09f,   -0.40f,  -641.83f,    -4.8f },
	{ VAPORATOR,     1581.98f,   -0.40f,  -620.72f,  -131.7f },
	{ VAPORATOR,     1582.24f,   -0.40f,  -595.54f,  -101.1f },
	{ VAPORATOR,     1584.84f,   -0.40f,  -575.88f,  -150.1f },
	{ VAPORATOR,     1585.77f,   -0.40f,  -555.10f,   -73.5f },
	{ VAPORATOR,     1598.84f,   -0.40f,  -643.04f,   151.7f },
	{ VAPORATOR,     1606.66f,   -0.40f,  -555.66f,    93.6f },
	{ VAPORATOR,     1619.00f,   -0.40f,  -645.97f,   -22.9f },
	{ VAPORATOR,     1629.24f,   -0.40f,  -555.77f,    30.6f },
	{ VAPORATOR,     1642.98f,   -0.40f,  -645.92f,   156.8f },
	{ VAPORATOR,     1647.06f,   -0.40f,  -556.91f,   -98.2f },
	{ VAPORATOR,     1663.10f,   -0.40f,  -649.05f,    45.1f },
	{ VAPORATOR,     1666.01f,   -0.40f,  -626.06f,    99.2f },
	{ VAPORATOR,     1669.44f,   -0.40f,  -581.70f,   135.8f },
	{ VAPORATOR,     1672.41f,   -0.40f,  -558.40f,  -135.1f },
	{ VAPORATOR,     1651.90f,   -0.40f,  -142.26f,   -11.6f },
	{ VAPORATOR,     1607.55f,   -0.40f,  -148.04f,  -146.6f },
	{ VAPORATOR,     1584.00f,   -0.40f,  -143.65f,    39.6f },
	{ VAPORATOR,     1667.19f,   -0.40f,  -117.25f,   100.4f },
	{ VAPORATOR,     1668.07f,   -0.40f,   -95.01f,  -176.2f },
	{ VAPORATOR,     1583.50f,   -0.40f,  -103.89f,   171.4f },
	{ VAPORATOR,     1667.43f,   -0.40f,   -77.13f,   -19.0f },
	{ VAPORATOR,     1669.20f,   -0.40f,   -55.66f,   135.5f },
	{ VAPORATOR,     1647.26f,   -0.40f,   -54.29f,  -151.4f },
	{ VAPORATOR,     1577.12f,   -0.40f,   -58.08f,    17.7f },
	{ VAPORATOR,     1712.21f,   -0.40f,   340.93f,  -171.1f },
	{ VAPORATOR,     1675.78f,   -0.40f,   313.03f,   176.4f },
	{ VAPORATOR,     1656.75f,   -0.40f,   303.23f,    55.7f },
	{ VAPORATOR,     1642.07f,   -0.40f,   287.33f,    95.7f },
	{ VAPORATOR,     1626.89f,   -0.40f,   305.06f,    18.9f },
	{ VAPORATOR,     1686.04f,   -0.40f,   379.78f,  -104.6f },
	{ VAPORATOR,     1618.40f,   -0.40f,   323.73f,    81.4f },
	{ VAPORATOR,     1674.90f,   -0.40f,   394.95f,    -6.9f },
	{ VAPORATOR,     1600.30f,   -0.40f,   343.99f,  -112.2f },
	{ VAPORATOR,     1658.40f,   -0.40f,   408.08f,    -4.9f },
	{ VAPORATOR,     1625.44f,   -0.40f,   386.45f,   -22.7f },
	{ VAPORATOR,     1604.48f,   -0.40f,   369.80f,   142.6f },
	{ VAPORATOR,     1592.01f,   -0.40f,   358.14f,  -155.2f },
	{ VAPORATOR,     1632.80f,   -0.40f,  1288.06f,   -82.4f },
	{ VAPORATOR,     1621.13f,   -0.40f,  1267.93f,   109.1f },
	{ VAPORATOR,     1612.18f,   -0.40f,  1249.75f,    97.7f },
	{ VAPORATOR,     1598.28f,   -0.40f,  1229.86f,   104.9f },
	{ VAPORATOR,     1587.98f,   -0.40f,  1212.98f,   168.0f },
	{ VAPORATOR,     1567.81f,   -0.40f,  1228.92f,    40.2f },
	{ VAPORATOR,     1549.76f,   -0.40f,  1241.69f,    64.2f },
	{ VAPORATOR,     1579.95f,   -0.40f,  1321.44f,  -112.9f },
	{ VAPORATOR,     1530.57f,   -0.40f,  1252.27f,    40.7f },
	{ VAPORATOR,     1551.07f,   -0.40f,  1319.06f,    -1.3f },
	{ VAPORATOR,      451.05f,   -0.40f,  1309.29f,  -154.8f },
	{ VAPORATOR,      455.07f,   -0.40f,  1334.83f,  -131.8f },
	{ VAPORATOR,      458.90f,   -0.40f,  1355.87f,    72.4f },
	{ VAPORATOR,      462.93f,   -0.40f,  1375.54f,   -42.8f },
	{ VAPORATOR,      468.29f,   -0.40f,  1286.70f,  -141.4f },
	{ VAPORATOR,      487.70f,   -0.40f,  1374.74f,   -48.6f },
	{ VAPORATOR,      490.53f,   -0.40f,  1283.86f,   -56.5f },
	{ VAPORATOR,      508.26f,   -0.40f,  1367.42f,  -124.4f },
	{ VAPORATOR,      512.66f,   -0.40f,  1280.44f,    -5.2f },
	{ VAPORATOR,      534.34f,   -0.36f,  1273.42f,   -42.7f },
	{ VAPORATOR,      538.95f,   -0.40f,  1295.91f,   166.4f },
	{ VAPORATOR,      544.94f,   -0.40f,  1316.50f,  -120.4f },
	{ VAPORATOR,      546.05f,   -0.40f,  1336.04f,   121.6f },
	{ VAPORATOR,      550.48f,   -0.40f,  1361.96f,    16.1f },
	{ VAPORATOR,    -1027.47f,   -0.40f,   243.92f,    71.4f },
	{ VAPORATOR,    -1046.01f,   -0.40f,   251.70f,    59.2f },
	{ VAPORATOR,    -1064.08f,   -0.40f,   258.80f,   118.4f },
	{ VAPORATOR,    -1084.76f,   -0.40f,   267.92f,   -77.7f },
	{ VAPORATOR,    -1100.28f,   -0.40f,   296.68f,    98.7f },
	{ VAPORATOR,    -1092.89f,   -0.40f,   316.55f,  -104.4f },
	{ VAPORATOR,    -1001.96f,   -0.40f,   305.86f,  -171.4f },
	{ VAPORATOR,    -1084.61f,   -0.40f,   335.48f,   175.2f },
	{ VAPORATOR,     -990.81f,   -0.40f,   325.11f,   -28.3f },
	{ VAPORATOR,    -1013.93f,   -0.40f,   332.74f,   130.0f },
	{ VAPORATOR,    -1055.45f,   -0.40f,   348.18f,   127.7f },
	{ VAPORATOR,    -1054.00f,   -0.40f,  -649.61f,  -149.7f },
	{ VAPORATOR,    -1071.80f,   -0.40f,  -637.72f,   118.2f },
	{ VAPORATOR,    -1091.80f,   -0.40f,  -628.92f,   112.9f },
	{ VAPORATOR,    -1097.70f,   -0.40f,  -598.69f,  -113.0f },
	{ VAPORATOR,    -1009.84f,   -0.40f,  -623.50f,    -2.4f },
	{ VAPORATOR,     -999.94f,   -0.40f,  -604.61f,  -124.1f },
	{ VAPORATOR,    -1077.38f,   -0.40f,  -556.64f,  -141.4f },
	{ VAPORATOR,     -988.07f,   -0.40f,  -587.12f,   -35.7f },
	{ VAPORATOR,    -1008.10f,   -0.40f,  -576.21f,    99.2f },
	{ VAPORATOR,    -1028.21f,   -0.40f,  -560.35f,   -67.1f },
	{ VAPORATOR,    -1046.05f,   -0.40f,  -550.45f,   114.1f },
	{ VAPORATOR,    -1065.11f,   -0.40f,  -542.65f,    39.0f },
	{ VAPORATOR,     -269.13f,   -0.40f,  1380.44f,     4.9f },
	{ VAPORATOR,     -261.23f,   -0.40f,  1357.48f,    47.6f },
	{ VAPORATOR,     -254.49f,   -0.40f,  1315.85f,   178.2f },
	{ VAPORATOR,     -244.36f,   -0.40f,  1295.52f,  -110.1f },
	{ VAPORATOR,     -291.60f,   -0.40f,  1370.12f,   149.3f },
	{ VAPORATOR,     -309.45f,   -0.40f,  1369.02f,    10.9f },
	{ VAPORATOR,     -288.37f,   -0.40f,  1280.29f,  -172.9f },
	{ VAPORATOR,     -332.21f,   -0.40f,  1360.85f,  -129.5f },
	{ VAPORATOR,     -307.13f,   -0.40f,  1277.97f,    33.8f },
	{ VAPORATOR,     -352.41f,   -0.40f,  1357.11f,  -134.0f },
	{ VAPORATOR,     -348.63f,   -0.40f,  1335.84f,   114.1f },
	{ VAPORATOR,     -334.86f,   -0.40f,  1291.36f,    69.1f },
	{ VAPORATOR,     -327.34f,   -0.38f,  1270.29f,   -90.5f },
	{ CASA_V2,        300.00f,   -0.30f, -1350.00f,   -55.8f },
	{ CASA_V2,        800.00f,   -0.30f, -1350.00f,   134.6f },
	{ CASA_V2,        -75.00f,   -0.30f, -1375.00f,     1.0f },
	{ CASA_V2,       1350.00f,   -0.30f, -1325.00f,   143.8f },
	{ CASA_V2,       1625.00f,   -0.30f,  -600.00f,     4.0f },
	{ CASA_V2,       1625.00f,   -0.30f,  -100.00f,   -93.2f },
	{ CASA_V2,       1650.00f,   -0.30f,   350.00f,  -126.5f },
	{ CASA_V2,        500.00f,   -0.30f,  1325.00f,    10.9f },
	{ CASA_V2,      -1050.00f,   -0.30f,   300.00f,   -67.4f },
	{ CASA_V2,      -1050.00f,   -0.30f,  -600.00f,   -59.2f },
	{ CASA_V2,       -300.00f,   -0.30f,  1325.00f,   164.4f },
	{ LARS,          1575.00f,   -0.30f,  1275.00f,  -146.7f },
	{ SANDCRAWLER,    997.00f,   -0.60f, -1750.00f,     0.0f },
	{ STALP,          292.93f,   -0.20f, -1324.98f,   -55.8f },
	{ STALP,          802.45f,   -0.20f, -1375.88f,   134.6f },
	{ STALP,          -57.94f,   -0.20f, -1355.38f,     1.0f },
	{ STALP,         1348.30f,   -0.20f, -1350.94f,   143.8f },
	{ STALP,         1643.06f,   -0.20f,  -581.30f,     4.0f },
	{ STALP,         1604.18f,   -0.20f,   -84.42f,   -93.2f },
	{ STALP,         1624.05f,   -0.20f,   351.61f,  -126.5f },
	{ STALP,         1550.10f,   -0.20f,  1267.53f,  -146.7f },
	{ STALP,          520.18f,   -0.20f,  1341.39f,    10.9f },
	{ STALP,        -1061.98f,   -0.20f,   323.08f,   -67.4f },
	{ STALP,        -1058.54f,   -0.20f,  -575.44f,   -59.2f },
	{ STALP,         -310.74f,   -0.20f,  1301.32f,   164.4f },
	{ STALP,          395.00f,    0.02f,  -347.00f,     0.0f },
	{ STALP,          470.00f,   -1.45f,  -313.00f,     0.0f },
	{ STALP,          545.00f,    0.65f,  -347.00f,     0.0f },
	{ STALP,          620.00f,    3.55f,  -313.00f,     0.0f },
	{ STALP,          695.00f,    8.41f,  -347.00f,     0.0f },
	{ STALP,          770.00f,    9.29f,  -313.00f,     0.0f },
	{ STALP,          845.00f,    3.05f,  -347.00f,     0.0f },
	{ STALP,          920.00f,    0.44f,  -313.00f,     0.0f },
	{ STALP,          995.00f,    0.68f,  -347.00f,     0.0f },
	{ STALP,         1070.00f,    4.50f,  -313.00f,     0.0f },
	{ FALEZA,       -1245.94f,   -4.00f,  -296.92f,  -161.7f },
	{ FALEZA,        -438.35f,   -4.00f, -1280.13f,    73.0f },
	{ FALEZA,         568.74f,   -4.00f, -1663.83f,    63.1f },
	{ FALEZA,        1930.69f,   -4.00f,  -435.69f,  -171.0f },
	{ FALEZA,        1614.47f,   -4.00f,   785.74f,    86.4f },
	{ FALEZA,         -45.91f,   -4.00f,  1563.91f,  -144.8f },
	{ FALEZA,       -1259.70f,   -4.00f,   560.80f,   133.7f },
	{ PIATRA_MARE1,  -788.11f,   69.96f,   138.14f,    68.2f },
	{ PIATRA_MARE1,  -641.68f,   72.08f,   863.65f,   112.0f },
	{ PIATRA_MARE1,  -350.35f,    9.15f,   399.30f,    76.7f },
	{ PIATRA_MARE1,  -978.59f,   -4.50f,   871.19f,   -10.6f },
	{ PIATRA_MARE1,   434.79f,   -4.08f,  -418.26f,    73.0f },
	{ PIATRA_MARE2,   458.17f,   -2.80f, -1241.08f,   -56.1f },
	{ PIATRA_MARE2,  -176.92f,   -3.30f,   627.12f,    74.0f },
	{ PIATRA_MARE2,  -160.64f,    5.58f,   499.89f,   149.8f },
	{ PIATRA_MARE3,  1311.94f,   38.72f,  1184.38f,  -160.6f },
	{ PIATRA_MARE3,  1344.01f,    5.14f,   800.03f,    49.1f },
	{ PIATRA_MARE3,   -16.29f,   40.08f,   265.93f,   103.9f },
	{ PIATRA_MARE3,   662.58f,   81.80f,   296.49f,  -152.2f },
	{ PIATRA_MARE3,   922.99f,   -3.90f,  1398.94f,  -130.8f },
	{ PIATRA_MARE3,  1409.17f,  -17.36f,   142.07f,  -108.3f },
	{ PIATRA_MEDIE1,   385.10f,    1.25f,  1218.18f,   -24.8f },
	{ PIATRA_MEDIE1,  -773.07f,  109.57f,    -2.21f,    -2.9f },
	{ PIATRA_MEDIE1,   467.74f,   -0.32f,  -655.49f,  -162.9f },
	{ PIATRA_MEDIE1,  1194.79f,   -1.80f, -1316.83f,    19.2f },
	{ PIATRA_MEDIE1,   357.99f,   56.49f,   802.37f,   -97.8f },
	{ PIATRA_MEDIE1, -1231.22f,   -1.80f,  -544.58f,   133.2f },
	{ PIATRA_MEDIE1,   394.84f,   66.12f,   515.89f,   161.0f },
	{ PIATRA_MEDIE1,  -553.43f,   43.92f,   492.46f,   106.1f },
	{ PIATRA_MEDIE1, -1309.65f,   -1.80f,   -12.18f,  -180.0f },
	{ PIATRA_MEDIE1,  -101.95f,   42.48f,   318.92f,   137.5f },
	{ PIATRA_MEDIE1,   955.52f,    9.00f,   156.36f,  -108.5f },
	{ PIATRA_MEDIE1,  -928.38f,    4.10f,  -347.46f,   104.5f },
	{ PIATRA_MEDIE1,   336.83f,    2.37f,  1205.57f,   -79.5f },
	{ PIATRA_MEDIE1,  -595.30f,  157.48f,   163.12f,   -10.2f },
	{ PIATRA_MEDIE1,   737.53f,   45.61f,    92.87f,    31.1f },
	{ PIATRA_MEDIE1,  -803.02f,   34.20f,   831.93f,   -35.2f },
	{ PIATRA_MEDIE1,    -2.35f,   -1.80f,   106.31f,  -163.9f },
	{ PIATRA_MEDIE2,  1017.26f,    3.91f, -1435.42f,   -53.4f },
	{ PIATRA_MEDIE2,  -968.32f,   -1.95f,    86.10f,    76.2f },
	{ PIATRA_MEDIE2,   412.48f,   30.38f, -1155.98f,    -9.8f },
	{ PIATRA_MEDIE2,  -179.43f,  148.54f,  -895.53f,   -49.9f },
	{ PIATRA_MEDIE2,  1452.16f,   -1.73f,   957.91f,    55.5f },
	{ PIATRA_MEDIE2,  -633.79f,  190.21f,  -410.30f,    53.8f },
	{ PIATRA_MEDIE2,   282.44f,   42.06f,  1038.89f,  -117.0f },
	{ PIATRA_MEDIE2,   324.17f,   93.75f,   317.85f,   -16.6f },
	{ PIATRA_MEDIE2,   435.57f,   63.33f,   228.66f,   164.8f },
	{ PIATRA_MEDIE2,    19.44f,   15.28f,   185.60f,   119.7f },
	{ PIATRA_MEDIE2,  -617.07f,   17.83f, -1218.53f,  -111.0f },
	{ PIATRA_MEDIE2,   916.99f,   36.62f,   802.91f,   -28.4f },
	{ PIATRA_MEDIE2,   760.72f,   44.87f,   406.12f,   -30.6f },
	{ PIATRA_MEDIE2,  -560.22f,   -1.95f,  1304.85f,   -79.0f },
	{ PIATRA_MEDIE2,  1258.74f,    2.81f,  -299.76f,    55.1f },
	{ PIATRA_MEDIE2,  1320.76f,    5.44f,  -622.45f,  -105.9f },
	{ PIATRA_MEDIE3,  1365.95f,    6.11f,  -216.79f,    85.5f },
	{ PIATRA_MEDIE3,  -557.82f,   87.38f,   770.85f,    86.3f },
	{ PIATRA_MEDIE3,  -657.43f,  170.93f,  -727.44f,   102.5f },
	{ PIATRA_MEDIE3,  -271.56f,   -1.50f,   100.22f,   -16.4f },
	{ PIATRA_MEDIE3,   877.41f,    5.29f,    88.06f,    74.8f },
	{ PIATRA_MEDIE3,  1318.88f,    0.36f,  -368.97f,   -24.7f },
	{ PIATRA_MEDIE3,  -555.97f,  164.09f,  -480.73f,   -21.2f },
	{ PIATRA_MEDIE3,   214.20f,   56.73f,   338.90f,    14.9f },
	{ PIATRA_MEDIE3,  -351.92f,   24.00f,  1019.97f,  -173.1f },
	{ PIATRA_MEDIE3,   288.90f,   57.27f,   845.53f,    68.7f },
	{ PIATRA_MEDIE3,   320.18f,   -1.50f, -1570.09f,     2.4f },
	{ PIATRA_MEDIE3,   117.04f,   43.64f,   400.43f,    74.7f },
	{ PIATRA_MEDIE3,  1431.53f,    3.41f,   -60.62f,    70.6f },
	{ PIATRA_MEDIE3,  1561.45f,   -0.68f,   627.36f,   124.5f },
	{ PIATRA_MEDIE3,  -631.96f,  174.04f,   111.84f,   -92.1f },
	{ PIATRA_MEDIE3,   121.50f,   50.49f,  1061.26f,    -8.1f },
	{ PIATRA_MEDIE3,   143.95f,   -1.50f,  1396.84f,   -46.6f },
	{ PIATRA_MICA1,  -986.23f,   -0.60f,   551.48f,    95.5f },
	{ PIATRA_MICA1,  1602.93f,   -0.60f,  -263.35f,   -41.9f },
	{ PIATRA_MICA1,   828.42f,    0.08f,   542.25f,    74.6f },
	{ PIATRA_MICA1,   725.37f,   77.46f,   888.98f,   173.9f },
	{ PIATRA_MICA1,   835.38f,   -0.60f, -1496.12f,   162.2f },
	{ PIATRA_MICA1,  -934.07f,    5.64f,  -642.21f,  -103.8f },
	{ PIATRA_MICA1,  -407.10f,   68.82f, -1477.52f,    24.0f },
	{ PIATRA_MICA1,  -870.83f,   40.90f,    28.60f,    -2.2f },
	{ PIATRA_MICA1,  -522.39f,  146.27f,  -320.19f,   111.7f },
	{ PIATRA_MICA1,  -773.43f,  106.57f,  -615.42f,    42.3f },
	{ PIATRA_MICA1,  -470.54f,   79.98f,   828.27f,   166.1f },
	{ PIATRA_MICA1,   -14.78f,  107.47f,   895.58f,    36.0f },
	{ PIATRA_MICA1, -1171.11f,   -0.60f,   270.01f,   -11.9f },
	{ PIATRA_MICA1,     8.57f,   23.30f,   366.78f,    84.3f },
	{ PIATRA_MICA1,  -319.25f,    2.82f,   732.50f,  -118.6f },
	{ PIATRA_MICA1,   -86.20f,  181.57f,  -905.46f,   147.6f },
	{ PIATRA_MICA1,   698.58f,   66.55f,   777.53f,    91.8f },
	{ PIATRA_MICA1,   805.42f,    0.02f,   549.28f,  -133.3f },
	{ PIATRA_MICA1,   739.42f,   50.37f,   768.59f,  -179.3f },
	{ PIATRA_MICA1,  1359.52f,    8.74f,   -41.36f,   115.3f },
	{ PIATRA_MICA2,   365.91f,  100.96f,   385.20f,   -35.8f },
	{ PIATRA_MICA2,  -406.76f,    5.60f,   656.60f,   149.9f },
	{ PIATRA_MICA2,  1722.54f,   -0.60f,  -205.41f,   -20.2f },
	{ PIATRA_MICA2,   179.68f,   25.67f,   605.19f,   169.2f },
	{ PIATRA_MICA2,  -604.11f,  219.97f,  -868.55f,    94.9f },
	{ PIATRA_MICA2,  1369.10f,    8.00f,  -709.47f,   138.5f },
	{ PIATRA_MICA2,    36.13f,   47.72f,   321.87f,  -162.2f },
	{ PIATRA_MICA2,   406.42f,   -0.60f,  1340.58f,    23.7f },
	{ PIATRA_MICA2,  -103.88f,  181.95f,  -930.02f,    93.3f },
	{ PIATRA_MICA2,  -831.39f,   68.65f,  -219.38f,   163.4f },
	{ PIATRA_MICA2,   341.22f,   45.18f,   562.82f,   -55.3f },
	{ PIATRA_MICA2,  1364.06f,    7.67f,    -0.99f,   -29.1f },
	{ PIATRA_MICA2,   851.76f,    1.80f,   508.94f,     7.1f },
	{ PIATRA_MICA2,  -828.83f,   30.07f,   758.27f,    32.4f },
	{ PIATRA_MICA2,  -250.41f,   30.06f,   381.85f,    92.9f },
	{ PIATRA_MICA2,   864.61f,    3.56f, -1062.30f,  -116.5f },
	{ PIATRA_MICA2,  -720.34f,   75.34f,   264.16f,    41.7f },
	{ PIATRA_MICA2,  1368.08f,   -0.23f, -1223.70f,   106.3f },
	{ PIATRA_MICA2,   506.73f,   83.03f,   799.06f,   -73.1f },
	{ PIATRA_MICA2,  1444.34f,    0.54f,   877.90f,  -124.8f },
	{ PIATRA_MICA2,  1061.52f,  -35.13f,   269.84f,    53.9f },
	{ PIATRA_MICA2,  -262.09f,    4.18f,   730.33f,    65.8f },
	{ PIATRA_MICA2,    72.99f,   57.02f,   298.30f,   -60.2f },
	{ PIATRA_MICA2,   237.89f,  196.84f,  -888.25f,   -86.5f },
	{ PIATRA_MICA2,  1255.51f,   11.55f,     7.52f,   -19.2f },
	{ PIATRA_MICA2,   908.01f,    6.20f,   224.73f,   -94.2f },
};
const int NR_DESERT = sizeof(desert) / sizeof(desert[0]);

// ---- oamenii si masinile din desert: fermieri, droizi, landspeedere, tuskeni de paza, caravana jawa ----
static const Plasare locuitoriDesert[] = {
	{ JAWA,           975.00f,    0.00f, -1696.38f,   160.8f },
	{ JAWA,           980.60f,    0.00f, -1696.45f,   163.9f },
	{ JAWA,           986.64f,    0.00f, -1697.02f,  -152.6f },
	{ JAWA,           991.94f,    0.00f, -1695.54f,   152.0f },
	{ JAWA,           996.23f,    0.00f, -1696.84f,   172.5f },
	{ JAWA,          1001.84f,    0.00f, -1697.14f,  -161.9f },
	{ JAWA,          1007.32f,    0.00f, -1696.30f,  -172.9f },
	{ JAWA,          1013.78f,    0.00f, -1695.40f,   150.3f },
	{ JAWA,          1018.86f,    0.00f, -1696.16f,  -161.7f },
	{ JAWA,           961.82f,    0.00f, -1706.33f,   -45.5f },
	{ JAWA,           999.20f,    0.00f, -1707.52f,    37.5f },
	{ JAWA,           995.30f,    0.00f, -1707.69f,   109.2f },
	{ JAWA,          1008.34f,    0.00f, -1712.85f,   -97.3f },
	{ JAWA,           988.99f,    0.00f, -1710.41f,    91.6f },
	{ JAWA,          1012.50f,    0.00f, -1708.69f,   158.2f },
	{ RODIAN,         300.31f,    0.00f, -1383.46f,    82.1f },
	{ RODIAN,         -60.29f,    0.00f, -1396.04f,   -62.2f },
	{ RODIAN,        1670.04f,    0.00f,   371.87f,   131.8f },
	{ RODIAN,        1560.47f,    0.00f,  1309.80f,    76.5f },
	{ TWILEK_F,       805.23f,    0.00f, -1324.50f,   -17.3f },
	{ TWILEK_F,      1372.49f,    0.00f, -1303.25f,   104.3f },
	{ TWILEK_F,      1636.52f,    0.00f,   324.92f,   -78.6f },
	{ TWILEK_M,      -108.27f,    0.00f, -1365.96f,    46.1f },
	{ TWILEK_M,      1655.28f,    0.00f,  -615.02f,  -160.7f },
	{ TWILEK_M,      1625.78f,    0.00f,  -130.57f,  -179.1f },
	{ TWILEK_M,       513.46f,    0.00f,  1301.55f,   147.3f },
	{ TWILEK_M,     -1077.16f,    0.00f,   320.56f,  -148.1f },
	{ TWILEK_M,     -1023.83f,    0.00f,  -566.03f,   175.7f },
	{ TWILEK_M,      -291.07f,    0.00f,  1294.36f,    33.8f },
	{ EOPIE,          274.88f,    0.00f, -1399.34f,   105.6f },
	{ EOPIE,          -97.65f,    0.00f, -1347.35f,    64.4f },
	{ EOPIE,         1589.15f,    0.00f,  -586.27f,  -173.7f },
	{ EOPIE,         1661.31f,    0.00f,  -107.69f,    20.8f },
	{ EOPIE,         1530.62f,    0.00f,  1301.47f,   -66.8f },
	{ EOPIE,          458.18f,    0.00f,  1300.79f,  -148.9f },
	{ EOPIE,        -1032.92f,    0.00f,  -567.16f,  -120.6f },
	{ DROID,          299.05f,    0.00f, -1319.27f,   125.3f },
	{ DROID,          789.66f,    0.00f, -1385.69f,    15.6f },
	{ DROID,          833.99f,    0.00f, -1359.82f,   -47.7f },
	{ DROID,          -50.99f,    0.00f, -1412.89f,    57.2f },
	{ DROID,          -48.78f,    0.00f, -1334.92f,  -165.8f },
	{ DROID,         1319.72f,    0.01f, -1284.41f,   112.3f },
	{ DROID,         1603.96f,    0.00f,  -576.53f,  -113.1f },
	{ DROID,         1658.72f,    0.00f,   -86.73f,   -26.1f },
	{ DROID,         1648.37f,    0.00f,   325.01f,    19.3f },
	{ DROID,         1604.18f,    0.00f,  1238.50f,    20.1f },
	{ DROID,          538.57f,    0.00f,  1359.32f,   124.4f },
	{ DROID,        -1043.50f,    0.00f,   337.77f,    79.2f },
	{ DROID,        -1091.63f,    0.00f,   285.11f,  -138.5f },
	{ DROID,        -1076.14f,    0.00f,  -619.29f,   -98.3f },
	{ DROID,        -1060.88f,    0.00f,  -643.23f,    60.1f },
	{ DROID,         -269.04f,    0.00f,  1351.15f,  -156.8f },
	{ DROID,         -265.90f,    0.00f,  1369.02f,  -137.9f },
	{ DROID,          975.00f,    0.00f, -1700.32f,   179.7f },
	{ DROID,          980.50f,    0.00f, -1700.72f,  -176.0f },
	{ DROID,          986.00f,    0.00f, -1700.56f,  -176.0f },
	{ DROID,          991.50f,    0.00f, -1699.60f,  -173.8f },
	{ DROID,          997.00f,    0.00f, -1700.40f,   175.8f },
	{ DROID,         1002.50f,    0.00f, -1700.87f,   176.6f },
	{ DROID,         1008.00f,    0.00f, -1699.99f,  -176.7f },
	{ DROID,         1013.50f,    0.00f, -1699.52f,  -173.8f },
	{ DROID,         1019.00f,    0.00f, -1699.75f,  -176.9f },
	{ X34,            316.87f,    1.20f, -1325.20f,    37.8f },
	{ X34,            821.06f,    1.20f, -1328.64f,  -138.3f },
	{ X34,            -45.00f,    1.20f, -1375.53f,    78.0f },
	{ X34,           1325.81f,    1.20f, -1342.74f,  -118.5f },
	{ X34,           1654.93f,    1.20f,  -602.09f,    87.0f },
	{ X34,           1623.33f,    1.20f,   -70.05f,   -11.6f },
	{ X34,           1632.18f,    1.20f,   374.13f,   -34.3f },
	{ X34,           1549.93f,    1.20f,  1291.48f,   -58.9f },
	{ X34,            529.46f,    1.20f,  1319.32f,    91.3f },
	{ X34,          -1038.48f,    1.20f,   327.70f,    13.7f },
	{ X34,          -1034.63f,    1.20f,  -574.24f,    34.2f },
	{ X34,           -271.11f,    1.20f,  1333.07f,   -98.7f },
};
const int NR_LOCUITORI_DESERT = sizeof(locuitoriDesert) / sizeof(locuitoriDesert[0]);

// ---- vehiculele imperiale: AT-ST, transporturi de trupe pe platforma de langa buncare, speeder bikes la poarta si parcate in oras ----
static const Plasare bazaImperiala[] = {
	{ TRANSPORT,      300.00f,    0.12f,  -520.00f,     0.0f },
	{ TRANSPORT,      322.00f,    0.12f,  -520.00f,     0.0f },
	{ TRANSPORT,      344.00f,    0.12f,  -520.00f,     0.0f },
};
const int NR_BAZA_IMPERIALA = sizeof(bazaImperiala) / sizeof(bazaImperiala[0]);

// ---- clientii cantinei: asezati pe canapele la mese, cu bratele spre pahare, si cativa jawa la tejghea ----
static const Plasare clientiCantina[] = {
	{ RODIAN_SEZAND,      537.36f,    2.58f,  -356.48f,   -90.0f },
	{ TWILEK_F_SEZAND,    531.89f,    2.58f,  -356.57f,    90.0f },
	{ TWILEK_M_SEZAND,    516.52f,    2.58f,  -356.48f,    90.0f },
	{ RODIAN_SEZAND,      516.44f,    2.58f,  -393.37f,    90.0f },
	{ TWILEK_F_SEZAND,    523.70f,    2.58f,  -393.52f,   -90.0f },
	{ TWILEK_M_SEZAND,    510.35f,    2.58f,  -394.07f,   -90.0f },
	{ RODIAN_SEZAND,      531.34f,    2.58f,  -392.65f,    90.0f },
	{ TWILEK_F_SEZAND,    548.40f,    2.58f,  -394.82f,     0.0f },
	{ TWILEK_M_SEZAND,    550.55f,    2.58f,  -357.27f,  -180.0f },
	{ RODIAN_SEZAND,      556.81f,    2.58f,  -365.32f,     0.0f },
	{ TWILEK_F_SEZAND,    488.39f,    2.58f,  -386.07f,    90.0f },
	{ TWILEK_M_SEZAND,    496.73f,    2.58f,  -361.22f,    90.0f },
	{ JAWA,               517.41f,    2.58f,  -370.70f,  -180.0f },
	{ JAWA,               525.60f,    2.58f,  -382.30f,     0.0f },
	{ JAWA,               531.87f,    2.58f,  -370.70f,  -180.0f },
};
const int NR_CLIENTI_CANTINA = sizeof(clientiCantina) / sizeof(clientiCantina[0]);
// barmanul: in spatele tejghelei de nord (tejgheaua e la z -372, el sta intre ea si aparatul din mijloc)
static const Plasare barman = { TWILEK_M, 521.00f, 2.58f, -374.20f, 0.0f };

// ---- garzile bazei: stormtroopers in grupe de 2-4 (poarta, AT-ST-uri, transporturi, platforme, fortareata, ziduri) ----
// x, y, z = pozitia pe sol, unghi = rotatia in jurul lui Y in grade (desenati cu modelul trooper, scalat 0.39)
struct Garda { float x, y, z, unghi; };
static const Garda garziBaza[] = {
	// poarta
	{   358.00f,   0.00f,  -341.00f,    90.0f },
	{   358.00f,   0.00f,  -337.00f,    90.0f },
	{   358.00f,   0.00f,  -319.00f,    90.0f },
	{   358.00f,   0.00f,  -323.00f,    90.0f },
	// transporturi
	{   318.00f,   0.11f,  -500.00f,     0.0f },
	{   322.00f,   0.11f,  -500.00f,     0.0f },
	{   326.00f,   0.11f,  -500.00f,     0.0f },
	// atst1
	{   255.00f,  -0.00f,  -240.00f,    90.0f },
	{   259.00f,   0.00f,  -240.00f,    90.0f },
	{   257.00f,   0.00f,  -236.00f,    90.0f },
	// hub
	{   -10.00f,   1.31f,  -228.00f,     0.0f },
	{    -6.00f,   1.31f,  -228.00f,     0.0f },
	{     8.00f,   1.31f,  -252.00f,   180.0f },
	{    12.00f,   1.31f,  -252.00f,   180.0f },
	// hex
	{   145.00f,   4.91f,  -150.00f,    45.0f },
	{   149.00f,   4.91f,  -152.00f,    45.0f },
	{  -137.00f,   4.91f,  -292.00f,   180.0f },
	{  -133.00f,   4.91f,  -292.00f,   180.0f },
	// fortareata
	{    -8.00f,   0.11f,  -440.00f,     0.0f },
	{     8.00f,   0.11f,  -440.00f,     0.0f },
	// punte pe stalpi stanga
	{  -386.00f,  29.72f,  -711.00f,     0.0f },
	// punte pe stalpi mijloc
	{  -286.00f,  29.72f,  -711.00f,     0.0f },
	// punte pe stalpi dreapta
	{  -192.00f,  29.72f,  -709.00f,     0.0f },
	// armuraria mare (in spatele usii de pe puntea de pe deal)
	{  -421.00f,  29.72f,  -671.00f,   -90.0f },
	{  -421.00f,  29.72f,  -649.00f,   -90.0f },
	// Garzi fixe in interior, pe lateralele intrarilor.
	// Coridorul dormitoarelor, cu fata spre usa estica.
	{ -332.00f, 0.914f, -449.65f, 90.0f },
	{ -332.00f, 0.914f, -437.95f, 90.0f },
	// Pe coridorul de la sala turbinelor, de o parte si de alta a celor doua intrari.
	{ 227.00f, -42.52f, -585.80f, 180.0f },
	{ 238.40f, -42.52f, -585.80f, 180.0f },
	{ 293.07f, -42.52f, -585.80f, 180.0f },
	{ 304.47f, -42.52f, -585.80f, 180.0f },
};
const int NR_GARZI_BAZA = sizeof(garziBaza) / sizeof(garziBaza[0]);

// ---- decorul interior al bazei (piese din Death Star Assets Pack): intrerupatoare langa usi si panouri cu butoane pe pereti ----
// x, y, z = punctul de jos-mijloc al piesei lipit de perete, unghi = rotatia in jurul lui Y (fata piesei se uita spre +Z inainte de rotatie), scala
enum TipDecor { COMUTATOR_USA, PANOU_BUTOANE_A, PANOU_BUTOANE_B };
struct PiesaDecor { TipDecor tip; float x, y, z, unghi, scala; };
static const PiesaDecor decorBaza[] = {
	// intrerupatoare de usa (cate unul langa fiecare usa, pe fiecare parte)
	// panouri cu butoane (varianta A)
	{ PANOU_BUTOANE_A,   236.39f,    1.51f,  -510.85f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -39.76f,   44.03f,  -810.00f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   236.39f,    1.51f,  -555.00f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   244.17f,  -41.92f,  -591.36f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,  -388.72f,    1.51f,  -469.76f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -52.36f,   44.03f,  -832.33f,     0.0f, 1.00f },
	{ PANOU_BUTOANE_A,   287.31f,  -41.92f,  -617.66f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,  -447.92f,    1.51f,  -465.00f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,  -475.00f,    1.51f,  -433.25f,     0.0f, 1.00f },
	{ PANOU_BUTOANE_A,   269.37f,  -41.92f,  -610.53f,     0.0f, 1.00f },
	{ PANOU_BUTOANE_A,   244.17f,  -41.92f,  -613.07f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,  -417.63f,    1.51f,  -451.31f,     0.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -13.04f,   44.03f,  -743.06f,    60.0f, 1.00f },
	{ PANOU_BUTOANE_A,   223.59f,  -41.92f,  -606.44f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   258.22f,  -41.92f,  -655.11f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -68.04f,   44.03f,  -791.92f,    90.0f, 1.00f },
	// panouri cu butoane (varianta B)
	{ PANOU_BUTOANE_A,  -478.84f,    1.51f,  -413.67f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,  -355.17f,    1.51f,  -412.45f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,  -450.55f,    1.51f,  -410.00f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,  -417.00f,    1.51f,  -412.45f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   274.97f,   -0.37f,  -695.06f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   290.00f,    1.51f,  -670.00f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   267.07f,    1.51f,  -557.04f,     0.0f, 1.00f },
	{ PANOU_BUTOANE_A,   307.89f,  -41.92f,  -600.00f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,  -388.72f,    1.51f,  -425.24f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,  -475.00f,    1.51f,  -454.34f,   180.0f, 1.00f },
	{ PANOU_BUTOANE_A,   238.50f,    1.51f,  -484.35f,  -180.0f, 1.00f },
	{ PANOU_BUTOANE_A,    38.09f,   44.03f,  -765.47f,   180.0f, 1.00f },
	{ PANOU_BUTOANE_A,   236.39f,    1.51f,  -535.00f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,    26.19f,   44.95f,  -730.86f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   287.31f,  -41.92f,  -640.00f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,    26.19f,   44.03f,  -697.05f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   260.00f,    1.51f,  -528.75f,   180.0f, 1.00f },
	// dormitoarele: in fiecare camera cate un panou pe fiecare perete lateral (ca in camera de la x -402.86)
	{ PANOU_BUTOANE_A,   -355.16f,    1.51f,   -469.76f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -326.88f,    1.51f,   -469.76f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -386.08f,    1.51f,   -469.76f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -357.80f,    1.51f,   -469.76f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -417.00f,    1.51f,   -469.76f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -419.64f,    1.51f,   -469.76f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -478.83f,    1.51f,   -469.76f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -450.55f,    1.51f,   -469.76f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -326.88f,    1.51f,   -412.45f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -386.08f,    1.51f,   -412.45f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -357.80f,    1.51f,   -412.45f,   -90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -447.92f,    1.51f,   -412.45f,    90.0f, 1.00f },
	{ PANOU_BUTOANE_A,   -419.64f,    1.51f,   -412.45f,   -90.0f, 1.00f },
};
const int NR_DECOR_BAZA = sizeof(decorBaza) / sizeof(decorBaza[0]);

// ---- mobilierul bazei: paturi supraetajate in dormitoarele stormtrooperilor + rastele cu blastere E-11 in camera cu arme ----
// x, y, z = pozitia pe podea, unghi = rotatia in jurul lui Y in grade
enum TipMobilier { PAT_SUPRAETAJAT, RASTEL_ARME };
struct PiesaMobilier { TipMobilier tip; float x, y, z, unghi; };
static const PiesaMobilier mobilierBaza[] = {
	// dormitoarele de pe coridorul de vest (10 camere, cate 2 paturi supraetajate)
	{ PAT_SUPRAETAJAT,  -348.55f,   0.91f,  -402.11f,  180.0f },
	{ PAT_SUPRAETAJAT,  -333.55f,   0.91f,  -402.11f,  180.0f },
	{ PAT_SUPRAETAJAT,  -348.55f,   0.91f,  -485.48f,    0.0f },
	{ PAT_SUPRAETAJAT,  -333.55f,   0.91f,  -485.48f,    0.0f },
	{ PAT_SUPRAETAJAT,  -379.45f,   0.91f,  -402.11f,  180.0f },
	{ PAT_SUPRAETAJAT,  -364.45f,   0.91f,  -402.11f,  180.0f },
	{ PAT_SUPRAETAJAT,  -379.45f,   0.91f,  -485.48f,    0.0f },
	{ PAT_SUPRAETAJAT,  -364.45f,   0.91f,  -485.48f,    0.0f },
	{ PAT_SUPRAETAJAT,  -410.35f,   0.91f,  -402.11f,  180.0f },
	{ PAT_SUPRAETAJAT,  -395.35f,   0.91f,  -402.11f,  180.0f },
	{ PAT_SUPRAETAJAT,  -410.35f,   0.91f,  -485.48f,    0.0f },
	{ PAT_SUPRAETAJAT,  -395.35f,   0.91f,  -485.48f,    0.0f },
	{ PAT_SUPRAETAJAT,  -441.25f,   0.91f,  -402.11f,  180.0f },
	{ PAT_SUPRAETAJAT,  -426.25f,   0.91f,  -402.11f,  180.0f },
	{ PAT_SUPRAETAJAT,  -441.25f,   0.91f,  -485.48f,    0.0f },
	{ PAT_SUPRAETAJAT,  -426.25f,   0.91f,  -485.48f,    0.0f },
	{ PAT_SUPRAETAJAT,  -472.20f,   0.91f,  -402.11f,  180.0f },
	{ PAT_SUPRAETAJAT,  -457.20f,   0.91f,  -402.11f,  180.0f },
	{ PAT_SUPRAETAJAT,  -472.20f,   0.91f,  -485.48f,    0.0f },
	{ PAT_SUPRAETAJAT,  -457.20f,   0.91f,  -485.48f,    0.0f },
	// camera cu arme de pe puntea cu stalpi (ghereta cu usa)
};
const int NR_MOBILIER_BAZA = sizeof(mobilierBaza) / sizeof(mobilierBaza[0]);

// ---- armuraria mare: camera x -490..-416.2, z -695..-625, podea y 29.72 (in spatele usii de pe puntea de pe deal) ----
// unghi: fata modelului e +Z; 90 = spre +X, -90 = spre -X, 180 = spre -Z
enum TipArmament { ARM_RASTEL_E11, ARM_PANOU_PISTOALE, ARM_LANSATOARE, ARM_TUN_EWEB, ARM_LAZI_MUNITIE, ARM_RAFT_DETONATOARE, ARM_MASA_ARMURIER };
struct PiesaArmament { TipArmament tip; float x, y, z, unghi; };
static const PiesaArmament armurerie[] = {
	{ ARM_RASTEL_E11,          -489.90f,  29.72f,   -683.50f,    90.0f },
	{ ARM_RASTEL_E11,          -489.90f,  29.72f,   -672.00f,    90.0f },
	{ ARM_LANSATOARE,          -489.90f,  29.72f,   -660.00f,    90.0f },
	{ ARM_RASTEL_E11,          -489.90f,  29.72f,   -648.00f,    90.0f },
	{ ARM_RASTEL_E11,          -489.90f,  29.72f,   -636.00f,    90.0f },
	{ ARM_PANOU_PISTOALE,      -481.50f,  29.72f,   -625.10f,   180.0f },
	{ ARM_RAFT_DETONATOARE,    -470.00f,  29.72f,   -625.10f,   180.0f },
	{ ARM_PANOU_PISTOALE,      -458.00f,  29.72f,   -625.10f,   180.0f },
	{ ARM_RAFT_DETONATOARE,    -446.00f,  29.72f,   -625.10f,   180.0f },
	{ ARM_LANSATOARE,          -434.00f,  29.72f,   -625.10f,   180.0f },
	{ ARM_RASTEL_E11,          -481.50f,  29.72f,   -694.90f,     0.0f },
	{ ARM_PANOU_PISTOALE,      -470.00f,  29.72f,   -694.90f,     0.0f },
	{ ARM_RASTEL_E11,          -458.00f,  29.72f,   -694.90f,     0.0f },
	{ ARM_RAFT_DETONATOARE,    -446.00f,  29.72f,   -694.90f,     0.0f },
	{ ARM_RASTEL_E11,          -434.00f,  29.72f,   -694.90f,     0.0f },
	{ ARM_RASTEL_E11,          -416.30f,  29.72f,   -682.50f,   -90.0f },
	{ ARM_PANOU_PISTOALE,      -416.30f,  29.72f,   -637.50f,   -90.0f },
	{ ARM_MASA_ARMURIER,       -453.00f,  29.72f,   -660.00f,     0.0f },
	{ ARM_MASA_ARMURIER,       -453.00f,  29.72f,   -647.00f,   180.0f },
	{ ARM_MASA_ARMURIER,       -453.00f,  29.72f,   -673.00f,     0.0f },
	{ ARM_TUN_EWEB,            -472.00f,  29.72f,   -678.00f,     0.0f },
	{ ARM_TUN_EWEB,            -472.00f,  29.72f,   -642.00f,     0.0f },
	{ ARM_TUN_EWEB,            -437.00f,  29.72f,   -660.00f,     0.0f },
	{ ARM_LAZI_MUNITIE,        -438.00f,  29.72f,   -684.00f,     0.0f },
	{ ARM_LAZI_MUNITIE,        -438.00f,  29.72f,   -636.00f,   180.0f },
	{ ARM_LAZI_MUNITIE,        -480.00f,  29.72f,   -660.00f,    90.0f },
	{ ARM_LAZI_MUNITIE,        -463.00f,  29.72f,   -686.00f,     0.0f },
	{ ARM_LAZI_MUNITIE,        -463.00f,  29.72f,   -634.00f,   180.0f },
};
const int NR_ARMURERIE = sizeof(armurerie) / sizeof(armurerie[0]);

// camera generatorului de putere si caldura (turbinele din subsolul din dreapta, x 172..359, z -584..-480)
// podeaua turbinelor e la y -42.52, podeaua de jos la y -79; unghi 0 = fata modelului spre +Z
enum TipGenerator { GEN_GENERATOR, GEN_CONSOLA, GEN_TEHNICIAN_TASTAND, GEN_TEHNICIAN_STAND };
struct PiesaGenerator { TipGenerator tip; float x, y, z, unghi; };
static const PiesaGenerator cameraGenerator[] = {
	{ GEN_CONSOLA,              232.70f,   -42.52f,   -509.00f,     0.0f },
	{ GEN_TEHNICIAN_TASTAND,    232.70f,   -42.52f,   -507.40f,   180.0f },
	{ GEN_CONSOLA,              293.00f,   -42.52f,   -536.50f,     0.0f },
	{ GEN_TEHNICIAN_STAND,      299.30f,   -42.52f,   -535.00f,     0.0f },
	{ GEN_GENERATOR,            204.00f,   -79.00f,   -537.00f,    30.0f },
	{ GEN_GENERATOR,            327.00f,   -79.00f,   -537.00f,   -30.0f },
	{ GEN_GENERATOR,            265.00f,   -79.00f,   -545.00f,     0.0f },
};
static const int NR_CAMERA_GENERATOR = sizeof(cameraGenerator) / sizeof(cameraGenerator[0]);

// main control (x -26..26, z -738..-696): Thrawn pe platforma rotunda (y 44.35), tehnicieni in groapa din fata geamului (y 38.63) si la panourile laterale
enum TipMainControl { MC_THRAWN, MC_TEHNICIAN_TASTAND, MC_TEHNICIAN_STAND };
struct PiesaMainControl { TipMainControl tip; float x, y, z, unghi; };
static const PiesaMainControl mainControl[] = {
	{ MC_THRAWN,                    0.30f,    44.35f,   -718.50f,     0.0f },
	{ MC_TEHNICIAN_TASTAND,       -13.30f,    38.63f,   -706.60f,     0.0f },
	{ MC_TEHNICIAN_TASTAND,        -5.70f,    38.63f,   -706.60f,     0.0f },
	{ MC_TEHNICIAN_TASTAND,         2.60f,    38.63f,   -706.60f,     0.0f },
	{ MC_TEHNICIAN_TASTAND,        10.20f,    38.63f,   -706.60f,     0.0f },
	{ MC_TEHNICIAN_STAND,         -25.80f,    43.43f,   -709.50f,   -90.0f },
	{ MC_TEHNICIAN_STAND,          25.40f,    43.43f,   -709.50f,    90.0f },
};
static const int NR_MAIN_CONTROL = sizeof(mainControl) / sizeof(mainControl[0]);

// sala de operatii = camera C2 de pe puntea cu stalpi (x -453..-393, z -624..-561, podea y 29.72): masa de operatie + droid in subcamera de sud (z -581..-562), medicamente/echipament + droid in subcamera de nord (z -623..-605), rezervoare bacta in hol
enum TipInfirmerie { INF_PAT_OPERATIE, INF_DROID_MEDICAL, INF_REZERVOR_BACTA, INF_MASUTA_INSTRUMENTE };
struct PiesaInfirmerie { TipInfirmerie tip; float x, y, z, unghi; };
static const PiesaInfirmerie infirmerie[] = {
	{ INF_PAT_OPERATIE,          -437.50f,    29.72f,   -571.50f,     0.0f },
	{ INF_DROID_MEDICAL,         -437.50f,    29.72f,   -568.40f,   180.0f },
	{ INF_MASUTA_INSTRUMENTE,    -446.00f,    29.72f,   -620.80f,     0.0f },
	{ INF_MASUTA_INSTRUMENTE,    -437.00f,    29.72f,   -620.80f,     0.0f },
	{ INF_MASUTA_INSTRUMENTE,    -428.00f,    29.72f,   -620.80f,     0.0f },
	{ INF_DROID_MEDICAL,         -437.00f,    29.72f,   -616.80f,   180.0f },
	{ INF_REZERVOR_BACTA,        -448.60f,    29.72f,   -598.50f,    90.0f },
	{ INF_REZERVOR_BACTA,        -448.60f,    29.72f,   -587.00f,    90.0f },
};
static const int NR_INFIRMERIE = sizeof(infirmerie) / sizeof(infirmerie[0]);

// ---- usile imperiale ale bazei (animate in cod: se deschid lateral cu E) ----
// x, y, z = mijlocul de jos al usii; unghi = rotatia in jurul lui Y (0 = usa in planul XY); latime, inaltime, grosime;
// seDeschide = 0 pentru usile fara pasaj in spate (raman inchise)
struct UsaImperiala { float x, y, z, unghi, latime, inaltime, grosime; int seDeschide; };
// usile turnului mic din curte (x -9..9, z -695..-680) au fost scoase: acolo e zid acum
static const UsaImperiala usiImperiale[] = {
	{   -183.51f,   29.72f,   -720.00f,  90.0f,  19.00f,  11.50f,  0.30f, 1 },
	{   -393.25f,   29.72f,   -660.16f,  90.0f,  15.17f,   7.80f,  0.30f, 1 },
	{   -393.20f,   29.72f,   -617.28f,  90.0f,   6.85f,   6.75f,  0.30f, 1 },
	{    232.70f,  -42.52f,   -582.67f,   0.0f,   6.85f,   6.74f,  0.80f, 1 },
	{    298.77f,  -42.52f,   -582.67f,   0.0f,   6.86f,   6.74f,  0.80f, 1 },
	{   -341.02f,    0.91f,   -452.83f,   0.0f,   6.86f,   6.75f,  0.80f, 1 },
	{   -341.02f,    0.91f,   -434.77f,   0.0f,   6.86f,   6.75f,  0.80f, 1 },
	{   -371.94f,    0.91f,   -452.83f,   0.0f,   6.86f,   6.75f,  0.80f, 1 },
	{   -371.94f,    0.91f,   -434.77f,   0.0f,   6.86f,   6.75f,  0.80f, 1 },
	{   -402.86f,    0.91f,   -452.83f,   0.0f,   6.86f,   6.75f,  0.80f, 1 },
	{   -402.86f,    0.91f,   -434.77f,   0.0f,   6.86f,   6.75f,  0.80f, 1 },
	{   -433.78f,    0.91f,   -452.83f,   0.0f,   6.86f,   6.75f,  0.80f, 1 },
	{   -433.78f,    0.91f,   -434.77f,   0.0f,   6.86f,   6.75f,  0.80f, 1 },
	{   -464.69f,    0.91f,   -452.83f,   0.0f,   6.85f,   6.75f,  0.80f, 1 },
	{   -464.69f,    0.91f,   -434.77f,   0.0f,   6.85f,   6.75f,  0.80f, 1 },
	{   -327.25f,    0.91f,   -443.80f,  90.0f,  15.09f,   7.78f,  1.37f, 1 },
	{    282.48f,    0.91f,   -665.54f,   0.0f,  15.09f,   7.78f,  1.37f, 1 },
	{   -416.25f,   29.72f,   -660.16f,  90.0f,  15.09f,   7.77f,  0.30f, 1 },
	{    175.90f,  -42.52f,   -522.60f,  90.0f,   8.00f,   7.70f,  0.30f, 0 },
};
const int NR_USI_IMPERIALE = sizeof(usiImperiale) / sizeof(usiImperiale[0]);

// ---- lumini punctuale (lampile bazei, cantina, bacta, generatoare); in shader intra cele mai apropiate 8 ----
struct LuminaPunct { float x, y, z, r, g, b, raza; };
// Surse calde sub bolti, in ordinea celor 8 vederi din harta de umbre.
static const LuminaPunct luminiCantina[8] = {
	{489.0f, 12.25f, -359.0f, 1.45f, 1.04f, 0.66f, 24.0f},
	{489.0f, 12.25f, -377.0f, 1.60f, 1.12f, 0.72f, 25.0f},
	{499.0f,  8.74f, -366.5f, 1.44f, 1.05f, 0.69f, 23.0f},
	{498.5f,  9.60f, -385.5f, 1.60f, 1.16f, 0.76f, 25.0f},
	{520.0f, 11.00f, -366.5f, 1.60f, 1.15f, 0.76f, 25.0f},
	{522.0f, 10.83f, -385.0f, 1.60f, 1.15f, 0.76f, 25.0f},
	{544.0f, 10.87f, -373.0f, 1.75f, 1.25f, 0.85f, 29.0f},
	{540.0f, 11.19f, -385.0f, 1.55f, 1.12f, 0.72f, 26.0f}
};

static const LuminaPunct luminiPunct[] = {
	{   -303.2f,   36.0f,   -392.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -303.2f,   36.0f,   -496.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -108.9f,    7.9f,   -503.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -118.0f,    4.7f,   -501.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -163.9f,    8.3f,   -559.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -193.3f,    5.3f,   -709.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -272.0f,    5.3f,   -709.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -350.6f,    5.3f,   -709.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -163.9f,   57.9f,   -588.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -162.4f,   30.8f,   -572.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -165.3f,   22.6f,   -567.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    254.4f,   67.9f,   -782.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    254.4f,   67.9f,   -753.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    254.1f,   67.5f,   -710.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    255.8f,   67.9f,   -730.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    310.5f,   67.9f,   -782.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    310.5f,   67.9f,   -753.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    310.3f,   67.5f,   -710.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    312.0f,   67.9f,   -730.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    254.4f,   40.3f,   -689.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    253.5f,   46.4f,   -687.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    310.5f,   40.3f,   -689.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    313.0f,   46.7f,   -687.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    230.4f,   37.8f,   -753.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    231.8f,   37.8f,   -729.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    229.0f,   37.8f,   -720.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    230.4f,   37.8f,   -696.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    230.4f,   38.9f,   -644.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    230.4f,   37.8f,   -668.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    334.5f,   37.8f,   -753.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    335.9f,   37.8f,   -729.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    333.1f,   37.8f,   -720.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    334.5f,   37.8f,   -696.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    334.5f,   38.9f,   -644.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    334.5f,   37.8f,   -668.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    229.9f,   10.3f,   -627.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    231.8f,   27.8f,   -637.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    334.0f,   10.3f,   -627.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    335.9f,   27.8f,   -637.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -112.6f,   98.1f,   -796.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -116.9f,   98.1f,   -787.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -114.7f,   98.1f,   -763.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -114.7f,   98.1f,   -735.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -112.6f,   98.1f,   -711.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -114.7f,   98.1f,   -692.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -116.9f,   98.1f,   -673.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -114.7f,   98.1f,   -650.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -114.7f,   98.1f,   -621.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -116.8f,   95.6f,   -557.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -112.6f,   98.1f,   -598.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -116.9f,   98.1f,   -588.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    112.1f,   98.1f,   -800.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    113.6f,   98.1f,   -782.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    114.3f,   98.1f,   -758.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    114.3f,   98.1f,   -735.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    116.4f,   98.1f,   -711.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    114.3f,   98.1f,   -692.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    112.1f,   98.1f,   -673.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    114.3f,   98.1f,   -650.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    114.3f,   98.1f,   -621.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    114.3f,   96.3f,   -558.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    116.4f,   98.1f,   -598.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    112.1f,   98.1f,   -588.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -116.8f,   80.9f,   -545.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -114.7f,   60.4f,   -533.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -115.0f,   16.5f,   -508.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -108.8f,   14.2f,   -506.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -114.7f,   35.9f,   -519.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    116.4f,   80.8f,   -545.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    114.3f,   60.4f,   -533.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    112.1f,    7.8f,   -503.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    116.4f,   15.7f,   -507.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    114.3f,   35.8f,   -519.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     66.6f,   59.8f,   -589.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     63.7f,   56.0f,   -587.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     63.7f,    9.6f,   -559.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     66.6f,    4.8f,   -557.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     66.6f,   30.8f,   -572.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     63.7f,   22.6f,   -567.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      2.0f,  111.0f,   -870.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -2.3f,  111.0f,   -871.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      2.0f,  111.0f,   -845.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -2.3f,  111.0f,   -835.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      2.0f,  111.0f,   -817.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -2.3f,  111.0f,   -807.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      2.0f,  111.0f,   -766.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -2.3f,  110.7f,   -761.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      2.0f,  111.0f,   -788.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -2.3f,  111.0f,   -779.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      2.0f,   82.5f,   -742.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -2.3f,   80.3f,   -740.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      2.0f,  105.4f,   -755.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -2.3f,   92.8f,   -747.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -64.1f,   59.8f,   -589.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -67.0f,   56.0f,   -587.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -64.1f,    9.6f,   -559.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -67.0f,    5.6f,   -557.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -64.1f,   30.8f,   -572.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -67.0f,   22.6f,   -567.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    163.4f,   57.9f,   -588.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    163.4f,    7.2f,   -558.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    164.9f,   30.8f,   -572.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    162.0f,   22.6f,   -567.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -412.8f,   39.0f,   -393.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -422.3f,   39.0f,   -390.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -389.2f,   39.0f,   -391.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -360.8f,   39.0f,   -391.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -317.9f,   39.0f,   -391.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -337.2f,   39.0f,   -393.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -412.8f,   39.0f,   -497.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -422.3f,   39.0f,   -494.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -389.2f,   39.0f,   -495.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -360.8f,   39.0f,   -495.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -317.9f,   39.0f,   -495.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -337.2f,   39.0f,   -497.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -62.5f,   61.9f,   -717.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -61.4f,   59.7f,   -733.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -71.2f,   56.8f,   -727.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -67.0f,   65.4f,   -753.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -64.1f,   65.4f,   -762.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     58.1f,   59.7f,   -731.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     66.6f,   65.4f,   -726.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     66.6f,   65.4f,   -759.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     63.7f,   65.4f,   -755.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    164.9f,   65.4f,   -718.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    162.0f,   65.4f,   -728.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    163.4f,   65.4f,   -695.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    163.4f,   65.4f,   -666.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    162.0f,   65.4f,   -633.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    164.9f,   65.4f,   -643.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    163.4f,   65.4f,   -602.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -67.0f,   65.4f,   -697.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -64.1f,   65.4f,   -679.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -67.0f,   65.4f,   -669.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -64.1f,   65.4f,   -650.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -67.0f,   65.4f,   -641.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -64.1f,   65.4f,   -600.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -67.0f,   65.4f,   -605.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -64.1f,   65.4f,   -622.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     66.6f,   65.4f,   -707.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     63.7f,   65.4f,   -697.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     66.6f,   65.4f,   -679.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     63.7f,   65.4f,   -669.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     66.6f,   65.4f,   -650.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     63.7f,   65.4f,   -641.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     66.6f,   65.4f,   -600.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     63.7f,   65.4f,   -605.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     66.6f,   65.4f,   -622.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -162.4f,   65.4f,   -697.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -164.8f,   65.4f,   -716.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -163.9f,   65.4f,   -674.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -163.9f,   65.4f,   -645.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -164.3f,   65.4f,   -603.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -162.4f,   65.4f,   -622.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      0.6f,   22.1f,   -690.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -0.8f,   22.1f,   -685.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      0.6f,   22.1f,   -672.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -0.8f,   22.1f,   -665.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -164.7f,   65.4f,   -730.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      0.6f,   22.1f,   -658.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -0.8f,   22.1f,   -657.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      0.6f,   15.1f,   -652.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -0.8f,   12.9f,   -650.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -369.8f,    0.0f,   -683.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -369.9f,    5.2f,   -681.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -377.3f,    9.5f,   -683.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -394.4f,    0.0f,   -681.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -369.4f,    4.0f,   -603.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -381.7f,    7.0f,   -604.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -349.9f,    0.0f,   -703.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -351.3f,    0.0f,   -728.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -271.3f,    0.0f,   -703.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -272.7f,    0.0f,   -728.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -192.6f,    0.0f,   -703.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -194.1f,    0.0f,   -728.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     -0.8f,    0.0f,   -665.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      0.6f,    0.0f,   -672.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -305.5f,   44.9f,   -472.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -305.5f,   44.9f,   -430.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -347.0f,   51.0f,   -413.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -305.6f,   44.9f,   -412.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -346.1f,   48.5f,   -455.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -305.6f,   44.9f,   -455.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -470.6f,   64.6f,   -414.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -346.4f,   48.9f,   -430.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -347.1f,   50.7f,   -472.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -56.2f,  130.9f,   -832.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -56.2f,  131.0f,   -775.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -82.5f,  130.9f,   -775.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     82.1f,  130.9f,   -832.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     82.1f,  131.0f,   -775.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     55.8f,  130.9f,   -775.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -145.9f,  128.5f,   -850.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -147.8f,  128.3f,   -741.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -204.0f,  128.3f,   -741.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    271.0f,   44.9f,   -684.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    271.1f,   44.9f,   -645.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    252.9f,   44.9f,   -644.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    313.6f,   44.9f,   -645.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    295.4f,   44.9f,   -644.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    205.6f,  128.5f,   -850.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    203.6f,  128.3f,   -741.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    147.4f,  128.3f,   -741.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    205.7f,  128.3f,   -759.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    205.7f,  129.0f,   -783.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    205.7f,  128.3f,   -802.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    205.7f,  127.7f,   -821.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    314.3f,   44.8f,   -673.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    271.8f,   44.8f,   -673.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -145.7f,  128.3f,   -759.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -145.7f,  129.0f,   -783.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -145.7f,  128.3f,   -802.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -145.7f,  127.7f,   -821.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     84.1f,  130.6f,   -804.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -54.2f,  130.6f,   -804.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    270.9f,   19.5f,   -534.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    270.5f,   19.5f,   -555.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -27.9f,   47.3f,   -719.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -26.2f,   43.7f,   -717.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -26.2f,   47.8f,   -702.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -562.9f,  277.8f,   -869.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    270.7f,   19.5f,   -488.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    270.5f,   19.5f,   -511.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    216.5f,   19.5f,   -534.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    216.6f,   19.5f,   -488.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    299.3f,  -30.9f,   -520.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    232.8f,  -30.9f,   -520.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -378.9f,   25.4f,   -603.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -379.6f,   24.3f,   -681.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -378.3f,   26.5f,   -683.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -473.2f,   64.3f,   -425.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -470.9f,   64.5f,   -472.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -82.5f,  131.0f,   -832.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     55.8f,  131.0f,   -832.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -205.9f,  128.6f,   -853.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -148.9f,  128.2f,   -859.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    295.9f,   44.9f,   -685.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    145.5f,  128.6f,   -853.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    202.5f,  128.2f,   -859.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    145.3f,  128.3f,   -825.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    145.3f,  127.7f,   -806.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    145.3f,  128.3f,   -757.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    145.3f,  128.3f,   -783.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    293.1f,   44.9f,   -669.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    250.6f,   44.9f,   -669.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -206.2f,  128.3f,   -825.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -206.2f,  127.7f,   -806.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -206.2f,  128.3f,   -757.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -206.2f,  128.3f,   -783.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     53.8f,  130.6f,   -803.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -84.5f,  130.6f,   -803.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -473.2f,   64.5f,   -454.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    216.8f,   19.5f,   -555.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     26.6f,   47.4f,   -719.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     25.9f,   43.7f,   -717.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     25.9f,   47.8f,   -702.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -560.0f,  277.8f,   -886.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    216.8f,   19.5f,   -511.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    299.3f,  -31.0f,   -530.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    232.7f,  -31.0f,   -530.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -356.9f,   64.9f,   -474.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -202.9f,  128.2f,   -859.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    148.5f,  128.2f,   -859.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -190.6f,   26.6f,   -712.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -272.0f,   24.4f,   -710.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -350.6f,   24.4f,   -710.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -190.1f,  128.3f,   -860.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -166.1f,  128.3f,   -860.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    161.3f,  128.3f,   -860.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    185.3f,  128.3f,   -860.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -384.4f,   64.5f,   -474.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -403.3f,   63.9f,   -474.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -453.8f,   64.5f,   -474.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -426.9f,   64.5f,   -474.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -321.3f,   44.9f,   -475.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -321.3f,   44.9f,   -433.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    256.5f,   19.5f,   -556.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    231.6f,   19.5f,   -556.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -547.7f,  277.8f,   -883.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -546.5f,  277.8f,   -874.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    256.5f,   19.5f,   -512.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    231.6f,   19.5f,   -512.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    263.6f,  -36.3f,   -515.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    265.5f,  -36.3f,   -515.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -359.9f,   64.4f,   -413.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -161.7f,  128.3f,   -739.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -185.7f,  128.3f,   -739.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    189.7f,  128.3f,   -739.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    165.7f,  128.3f,   -739.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -452.4f,   64.5f,   -412.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -424.1f,   64.5f,   -412.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -400.4f,   65.2f,   -412.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -391.0f,   63.9f,   -412.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -316.7f,   44.8f,   -454.5f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -316.7f,   44.8f,   -411.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     16.8f,   48.2f,   -737.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -17.2f,   48.2f,   -737.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    256.5f,   19.5f,   -529.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    256.5f,   19.5f,   -484.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    231.6f,   19.5f,   -529.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    231.6f,   19.5f,   -484.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -289.4f,   12.5f,   -391.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -288.9f,   11.6f,   -495.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    107.9f,   97.5f,   -555.3f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -330.0f,   15.0f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -270.0f,   15.0f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -210.0f,   15.0f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -150.0f,   15.0f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -90.0f,   15.0f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -30.0f,   15.0f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     30.0f,   15.0f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{     90.0f,   15.1f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    150.0f,   15.0f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    210.0f,   15.0f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    270.0f,   15.0f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    330.0f,   15.0f,     75.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,     50.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,    -10.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,    -70.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,   -130.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,   -190.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,   -250.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,   -310.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,   -370.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,   -430.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,   -490.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,   -550.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,   -610.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,   -670.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    365.9f,   15.0f,   -730.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    374.1f,   25.0f,   -325.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -487.1f,   36.9f,   -690.6f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -487.9f,   36.9f,   -672.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -487.9f,   36.9f,   -648.0f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -487.1f,   36.9f,   -628.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -470.0f,   36.9f,   -692.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -470.0f,   36.9f,   -627.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -429.2f,   36.9f,   -692.9f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -429.2f,   36.9f,   -627.1f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -75.5f,   48.2f,   -723.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    -38.0f,   48.2f,   -727.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    209.5f,  -12.6f,   -727.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    209.5f,  -12.6f,   -723.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    247.0f,  -12.6f,   -727.2f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{    247.0f,  -12.6f,   -723.4f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -396.2f,   34.1f,   -597.8f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{   -396.2f,   34.1f,   -587.7f,  0.85f, 0.88f, 0.95f,  32.0f },   // panou
	{      0.0f,   49.5f,   -717.0f,  1.00f, 1.00f, 1.05f,  38.0f },   // main control
	{   -461.2f,    8.0f,   -444.0f,  1.00f, 1.00f, 1.05f,  38.0f },   // coridor dormitoare
	{   -423.8f,    8.0f,   -444.0f,  1.00f, 1.00f, 1.05f,  38.0f },   // coridor dormitoare
	{   -386.2f,    8.0f,   -444.0f,  1.00f, 1.00f, 1.05f,  38.0f },   // coridor dormitoare
	{   -348.8f,    8.0f,   -444.0f,  1.00f, 1.00f, 1.05f,  38.0f },   // coridor dormitoare
	{   -438.0f,   36.5f,   -608.5f,  1.00f, 1.00f, 1.05f,  38.0f },   // C2 infirmerie
	{   -438.0f,   36.5f,   -577.5f,  1.00f, 1.00f, 1.05f,  38.0f },   // C2 infirmerie
	{   -408.0f,   36.5f,   -608.5f,  1.00f, 1.00f, 1.05f,  38.0f },   // C2 infirmerie
	{   -408.0f,   36.5f,   -577.5f,  1.00f, 1.00f, 1.05f,  38.0f },   // C2 infirmerie
	{   -471.8f,   41.0f,   -677.8f,  1.00f, 1.00f, 1.05f,  38.0f },   // armurerie
	{   -471.8f,   41.0f,   -643.2f,  1.00f, 1.00f, 1.05f,  38.0f },   // armurerie
	{   -435.2f,   41.0f,   -677.8f,  1.00f, 1.00f, 1.05f,  38.0f },   // armurerie
	{   -435.2f,   41.0f,   -643.2f,  1.00f, 1.00f, 1.05f,  38.0f },   // armurerie
	{    190.7f,  -37.0f,   -566.7f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    190.7f,  -37.0f,   -532.0f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    190.7f,  -37.0f,   -497.3f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    228.1f,  -37.0f,   -566.7f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    228.1f,  -37.0f,   -532.0f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    228.1f,  -37.0f,   -497.3f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    265.5f,  -37.0f,   -566.7f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    265.5f,  -37.0f,   -532.0f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    265.5f,  -37.0f,   -497.3f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    302.9f,  -37.0f,   -566.7f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    302.9f,  -37.0f,   -532.0f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    302.9f,  -37.0f,   -497.3f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    340.3f,  -37.0f,   -566.7f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    340.3f,  -37.0f,   -532.0f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{    340.3f,  -37.0f,   -497.3f,  1.00f, 1.00f, 1.05f,  38.0f },   // sala generator
	{   -446.0f,   33.0f,   -598.5f,  0.25f, 0.85f, 0.70f,  14.0f },   // bacta
	{   -446.0f,   33.0f,   -587.0f,  0.25f, 0.85f, 0.70f,  14.0f },   // bacta
	{    204.0f,  -70.0f,   -537.0f,  1.00f, 0.55f, 0.25f,  40.0f },   // generator
	{    327.0f,  -70.0f,   -537.0f,  1.00f, 0.55f, 0.25f,  40.0f },   // generator
	{    265.0f,  -70.0f,   -545.0f,  1.00f, 0.55f, 0.25f,  40.0f },   // generator
	{   -341.02f,    8.9f,   -418.0f,  1.00f, 1.00f, 1.05f,  22.0f },   // dormitor
	{   -341.02f,    8.9f,   -469.0f,  1.00f, 1.00f, 1.05f,  22.0f },   // dormitor
	{   -371.94f,    8.9f,   -418.0f,  1.00f, 1.00f, 1.05f,  22.0f },   // dormitor
	{   -371.94f,    8.9f,   -469.0f,  1.00f, 1.00f, 1.05f,  22.0f },   // dormitor
	{   -402.86f,    8.9f,   -418.0f,  1.00f, 1.00f, 1.05f,  22.0f },   // dormitor
	{   -402.86f,    8.9f,   -469.0f,  1.00f, 1.00f, 1.05f,  22.0f },   // dormitor
	{   -433.78f,    8.9f,   -418.0f,  1.00f, 1.00f, 1.05f,  22.0f },   // dormitor
	{   -433.78f,    8.9f,   -469.0f,  1.00f, 1.00f, 1.05f,  22.0f },   // dormitor
	{   -464.69f,    8.9f,   -418.0f,  1.00f, 1.00f, 1.05f,  22.0f },   // dormitor
	{   -464.69f,    8.9f,   -469.0f,  1.00f, 1.00f, 1.05f,  22.0f },   // dormitor
};
const int NR_LUMINI_PUNCT = sizeof(luminiPunct) / sizeof(luminiPunct[0]);

// Centrul fetei de sus a lampii, la inaltimea tavanului din model.
struct LampaTavan { float x, y, z; };
static const LampaTavan lampiTavan[] = {
	{     0.00f,  52.120f,  -717.00f },   // main control
	{  -461.20f,   8.687f,  -444.00f },   // coridor dormitoare
	{  -423.80f,   8.687f,  -444.00f },   // coridor dormitoare
	{  -386.20f,   8.687f,  -444.00f },   // coridor dormitoare
	{  -348.80f,   8.687f,  -444.00f },   // coridor dormitoare
	{  -438.00f,  38.400f,  -608.50f },   // C2 infirmerie
	{  -438.00f,  38.400f,  -577.50f },   // C2 infirmerie
	{  -408.00f,  38.400f,  -608.50f },   // C2 infirmerie
	{  -408.00f,  38.400f,  -577.50f },   // C2 infirmerie
	{  -471.80f,  44.000f,  -677.80f },   // armurerie
	{  -471.80f,  44.000f,  -643.20f },   // armurerie
	{  -435.20f,  44.000f,  -677.80f },   // armurerie
	{  -435.20f,  44.000f,  -643.20f },   // armurerie
	{   190.70f,  -9.860f,  -566.70f },   // sala generator
	{   190.70f,  -6.000f,  -532.00f },   // sala generator
	{   190.70f,  -6.000f,  -497.30f },   // sala generator
	{   228.10f,  -9.860f,  -566.70f },   // sala generator
	{   228.10f,  -6.000f,  -532.00f },   // sala generator
	{   228.10f,  -6.000f,  -497.30f },   // sala generator
	{   265.50f,  -9.860f,  -566.70f },   // sala generator
	{   265.50f,  -6.000f,  -532.00f },   // sala generator
	{   265.50f,  -6.000f,  -497.30f },   // sala generator
	{   302.90f,  -9.860f,  -566.70f },   // sala generator
	{   302.90f,  -6.000f,  -532.00f },   // sala generator
	{   302.90f,  -6.000f,  -497.30f },   // sala generator
	{   340.30f,  -9.860f,  -566.70f },   // sala generator
	{   340.30f,  -6.000f,  -532.00f },   // sala generator
	{   340.30f,  -6.000f,  -497.30f },   // sala generator
	{  -446.00f,  38.400f,  -598.50f },   // bacta
	{  -446.00f,  38.400f,  -587.00f },   // bacta
	{   204.00f,  -6.000f,  -537.00f },   // generator
	{   327.00f,  -6.000f,  -537.00f },   // generator
	{   265.00f,  -6.000f,  -545.00f },   // generator
	{  -341.02f,   9.601f,  -418.00f },   // dormitor
	{  -341.02f,   9.601f,  -469.00f },   // dormitor
	{  -371.94f,   9.601f,  -418.00f },   // dormitor
	{  -371.94f,   9.601f,  -469.00f },   // dormitor
	{  -402.86f,   9.601f,  -418.00f },   // dormitor
	{  -402.86f,   9.601f,  -469.00f },   // dormitor
	{  -433.78f,   9.601f,  -418.00f },   // dormitor
	{  -433.78f,   9.601f,  -469.00f },   // dormitor
	{  -464.69f,   9.601f,  -418.00f },   // dormitor
	{  -464.69f,   9.601f,  -469.00f },   // dormitor
};
const int NR_LAMPI_TAVAN = sizeof(lampiTavan) / sizeof(lampiTavan[0]);


// ---- cetatenii care se plimba prin sat (intre usile cladirilor); restul locuitorilor stau pe loc ----
static const TipObiect tipuriCetateni[] = {
	RODIAN, TWILEK_F, JAWA, TWILEK_M, RODIAN, TWILEK_F, JAWA, TWILEK_M,
	RODIAN, TWILEK_F, JAWA, TWILEK_M, RODIAN, TWILEK_F, JAWA, TWILEK_M,
	RODIAN, TWILEK_F, JAWA, TWILEK_M, RODIAN, TWILEK_F, JAWA, TWILEK_M,
	RODIAN, TWILEK_F, JAWA, TWILEK_M, RODIAN, TWILEK_F, JAWA, TWILEK_M,
	RODIAN, TWILEK_F, JAWA, TWILEK_M, RODIAN, TWILEK_F, JAWA, TWILEK_M,
	RODIAN, TWILEK_F, JAWA, TWILEK_M, RODIAN, TWILEK_F, JAWA, TWILEK_M,
	RODIAN, TWILEK_F, JAWA, TWILEK_M, RODIAN, TWILEK_F, JAWA, JAWA,
	JAWA, JAWA,
};
const int NR_CETATENI = sizeof(tipuriCetateni) / sizeof(tipuriCetateni[0]);

// ---- usile glisante ale cladirilor din sat (scoase din hala/casa3/mare + usa noua la cantina) ----
// x, y, z = mijlocul de jos al usii; unghi = rotatia in jurul lui Y (normala usii spre exterior); inclinare = rotatia in jurul
// axei usii (unele usi sunt usor inclinate, ca peretele); gol = in spatele usii e un perete negru (cladirea nu are interior)
struct UsaSat { int cladire; float x, y, z, unghi, latime, inaltime, inclinare; int gol; };
// La hale si CASA3, pragurile urmeaza nisipul masurat la intrare. Soclul continua sub panta.
static const UsaSat usiSat[] = {
	{  0,    816.25f,    1.96f,   -704.09f,   129.5f,  3.60f,   6.80f,   0.0f, 1 },   // hala
	{  0,    811.16f,    1.96f,   -710.26f,   129.5f,  3.60f,   6.80f,   0.0f, 1 },   // hala
	{  1,   1085.42f,    0.17f,   -486.40f,   -44.4f,  3.60f,   6.80f,   0.0f, 1 },   // hala
	{  1,   1091.14f,    0.17f,   -480.80f,   -44.4f,  3.60f,   6.80f,   0.0f, 1 },   // hala
	{  2,    696.91f,   10.58f,   -234.28f,   -50.7f,  3.60f,   6.80f,   0.0f, 1 },   // hala
	{  2,    701.98f,   10.58f,   -228.09f,   -50.7f,  3.60f,   6.80f,   0.0f, 1 },   // hala
	{  3,    755.37f,    5.78f,   -872.08f,    -4.5f,  6.05f,  11.70f,  -5.3f, 1 },   // mare
	{  4,    815.97f,    9.31f,   -440.97f,    94.5f,  6.05f,  11.70f,  -5.3f, 1 },   // mare
	{  5,    737.64f,   11.73f,   -367.64f,     2.2f,  6.05f,  11.70f,  -5.3f, 1 },   // mare
	{  6,   1037.52f,    1.17f,   -391.93f,    89.1f,  3.40f,   6.73f,  -5.2f, 1 },   // casa3
	{  7,   1166.60f,   10.92f,   -671.54f,     3.7f,  3.40f,   6.73f,  -5.2f, 1 },   // casa3
	{  8,    941.55f,    2.41f,    -58.16f,   178.0f,  3.40f,   6.73f,  -5.2f, 1 },   // casa3
	{  9,    543.49f,    2.50f,   -739.04f,   153.6f,  3.40f,   6.73f,  -5.2f, 1 },   // casa3
	{ 10,    946.48f,    2.05f,   -766.99f,   174.7f,  3.40f,   6.73f,  -5.2f, 1 },   // casa3
	{ 11,    489.94f,    2.56f,   -348.63f,     0.0f,  5.78f,   6.99f,   0.0f, 0 },   // cantina
};
const int NR_USI_SAT = sizeof(usiSat) / sizeof(usiSat[0]);

// ---- traseele cetatenilor: calculate dinainte pe o grila (ocolesc casele, tarabele si oamenii care stau pe loc) ----
// un traseu merge de la usa deLa la usa la (indici in usiSat; POARTA = poarta bazei imperiale)
// x, y, z = punctele traseului (y = inaltimea solului acolo)
const int POARTA = -1;
struct PunctTraseu { float x, y, z; };
struct Traseu { int deLa, la, inceput, nrPuncte; };
static const PunctTraseu puncteTrasee[] = {
	{ 819.25f, 2.00f, -706.75f }, { 813.25f, 2.00f, -712.75f }, { 813.25f, 2.00f, -712.75f }, { 819.25f, 2.00f, -706.75f },
	{ 819.25f, 2.00f, -706.75f }, { 871.75f, 2.00f, -679.75f }, { 912.25f, 2.00f, -636.25f }, { 960.25f, 2.40f, -603.25f },
	{ 1003.75f, 2.05f, -562.75f }, { 1041.25f, 0.89f, -517.75f }, { 1081.75f, -0.15f, -481.75f }, { 1083.25f, -0.00f, -483.25f },
	{ 1083.25f, -0.00f, -483.25f }, { 1081.75f, -0.15f, -481.75f }, { 1041.25f, 0.89f, -517.75f }, { 1003.75f, 2.05f, -562.75f },
	{ 960.25f, 2.40f, -603.25f }, { 912.25f, 2.00f, -636.25f }, { 871.75f, 2.00f, -679.75f }, { 819.25f, 2.00f, -706.75f },
	{ 819.25f, 2.00f, -706.75f }, { 793.75f, 2.00f, -744.25f }, { 733.75f, 2.00f, -744.25f }, { 678.25f, 2.00f, -723.25f },
	{ 618.25f, 1.98f, -723.25f }, { 564.25f, 2.75f, -747.25f }, { 544.75f, 3.46f, -742.75f }, { 544.75f, 3.46f, -742.75f },
	{ 564.25f, 2.75f, -747.25f }, { 618.25f, 1.98f, -723.25f }, { 678.25f, 2.00f, -723.25f }, { 733.75f, 2.00f, -744.25f },
	{ 793.75f, 2.00f, -744.25f }, { 819.25f, 2.00f, -706.75f }, { 819.25f, 2.00f, -706.75f }, { 856.75f, 2.35f, -751.75f },
	{ 912.25f, 2.00f, -774.25f }, { 946.75f, 2.19f, -772.75f }, { 946.75f, 2.16f, -769.75f }, { 946.75f, 2.16f, -769.75f },
	{ 946.75f, 2.19f, -772.75f }, { 912.25f, 2.00f, -774.25f }, { 856.75f, 2.35f, -751.75f }, { 819.25f, 2.00f, -706.75f },
	{ 819.25f, 2.00f, -706.75f }, { 838.75f, 2.35f, -687.25f }, { 837.25f, 2.35f, -660.25f }, { 784.75f, 2.00f, -634.75f },
	{ 742.75f, 2.00f, -592.75f }, { 708.25f, 2.06f, -544.75f }, { 688.75f, 5.27f, -489.25f }, { 646.75f, 4.97f, -447.25f },
	{ 628.75f, 4.68f, -391.75f }, { 588.25f, 2.63f, -349.75f }, { 532.75f, 1.04f, -328.75f }, { 489.25f, -0.08f, -340.75f },
	{ 489.25f, -0.50f, -343.75f }, { 489.25f, -0.50f, -343.75f }, { 489.25f, -0.08f, -340.75f }, { 532.75f, 1.04f, -328.75f },
	{ 588.25f, 2.63f, -349.75f }, { 628.75f, 4.68f, -391.75f }, { 646.75f, 4.97f, -447.25f }, { 688.75f, 5.27f, -489.25f },
	{ 708.25f, 2.06f, -544.75f }, { 742.75f, 2.00f, -592.75f }, { 784.75f, 2.00f, -634.75f }, { 837.25f, 2.35f, -660.25f },
	{ 838.75f, 2.35f, -687.25f }, { 819.25f, 2.00f, -706.75f }, { 813.25f, 2.00f, -712.75f }, { 865.75f, 2.00f, -685.75f },
	{ 904.75f, 2.00f, -640.75f }, { 954.25f, 2.24f, -609.25f }, { 997.75f, 2.18f, -570.25f }, { 1038.25f, 1.23f, -526.75f },
	{ 1077.25f, -0.33f, -481.75f }, { 1083.25f, -0.00f, -483.25f }, { 1083.25f, -0.00f, -483.25f }, { 1077.25f, -0.33f, -481.75f },
	{ 1038.25f, 1.23f, -526.75f }, { 997.75f, 2.18f, -570.25f }, { 954.25f, 2.24f, -609.25f }, { 904.75f, 2.00f, -640.75f },
	{ 865.75f, 2.00f, -685.75f }, { 813.25f, 2.00f, -712.75f }, { 813.25f, 2.00f, -712.75f }, { 808.75f, 2.00f, -736.75f },
	{ 750.25f, 2.00f, -744.25f }, { 694.75f, 2.00f, -723.25f }, { 634.75f, 2.35f, -723.25f }, { 577.75f, 2.16f, -739.75f },
	{ 544.75f, 3.46f, -742.75f }, { 544.75f, 3.46f, -742.75f }, { 577.75f, 2.16f, -739.75f }, { 634.75f, 2.35f, -723.25f },
	{ 694.75f, 2.00f, -723.25f }, { 750.25f, 2.00f, -744.25f }, { 808.75f, 2.00f, -736.75f }, { 813.25f, 2.00f, -712.75f },
	{ 813.25f, 2.00f, -712.75f }, { 855.25f, 2.35f, -753.25f }, { 910.75f, 2.00f, -772.75f }, { 946.75f, 2.19f, -772.75f },
	{ 946.75f, 2.16f, -769.75f }, { 946.75f, 2.16f, -769.75f }, { 946.75f, 2.19f, -772.75f }, { 910.75f, 2.00f, -772.75f },
	{ 855.25f, 2.35f, -753.25f }, { 813.25f, 2.00f, -712.75f }, { 1083.25f, -0.00f, -483.25f }, { 1089.25f, 0.02f, -478.75f },
	{ 1089.25f, 0.02f, -478.75f }, { 1083.25f, -0.00f, -483.25f }, { 1083.25f, -0.00f, -483.25f }, { 1065.25f, 0.08f, -427.75f },
	{ 1041.25f, 1.33f, -391.75f }, { 1041.25f, 1.33f, -391.75f }, { 1065.25f, 0.08f, -427.75f }, { 1083.25f, -0.00f, -483.25f },
	{ 1083.25f, -0.00f, -483.25f }, { 1051.75f, 1.06f, -505.75f }, { 1083.25f, 3.20f, -540.25f }, { 1140.25f, 6.30f, -555.25f },
	{ 1167.25f, 8.68f, -607.75f }, { 1167.25f, 10.86f, -667.75f }, { 1167.25f, 10.86f, -667.75f }, { 1167.25f, 8.68f, -607.75f },
	{ 1140.25f, 6.30f, -555.25f }, { 1083.25f, 3.20f, -540.25f }, { 1051.75f, 1.06f, -505.75f }, { 1083.25f, -0.00f, -483.25f },
	{ 1083.25f, -0.00f, -483.25f }, { 1048.75f, 0.41f, -507.25f }, { 1012.75f, 1.83f, -553.75f }, { 991.75f, 3.00f, -609.25f },
	{ 991.75f, 2.87f, -667.75f }, { 988.75f, 3.10f, -726.25f }, { 958.75f, 2.75f, -777.25f }, { 946.75f, 2.16f, -769.75f },
	{ 946.75f, 2.16f, -769.75f }, { 958.75f, 2.75f, -777.25f }, { 988.75f, 3.10f, -726.25f }, { 991.75f, 2.87f, -667.75f },
	{ 991.75f, 3.00f, -609.25f }, { 1012.75f, 1.83f, -553.75f }, { 1048.75f, 0.41f, -507.25f }, { 1083.25f, -0.00f, -483.25f },
	{ 1089.25f, 0.02f, -478.75f }, { 1063.75f, 0.17f, -426.25f }, { 1041.25f, 1.33f, -391.75f }, { 1041.25f, 1.33f, -391.75f },
	{ 1063.75f, 0.17f, -426.25f }, { 1089.25f, 0.02f, -478.75f }, { 1089.25f, 0.02f, -478.75f }, { 1051.75f, 1.06f, -505.75f },
	{ 1083.25f, 3.20f, -540.25f }, { 1140.25f, 6.30f, -555.25f }, { 1167.25f, 8.68f, -607.75f }, { 1167.25f, 10.86f, -667.75f },
	{ 1167.25f, 10.86f, -667.75f }, { 1167.25f, 8.68f, -607.75f }, { 1140.25f, 6.30f, -555.25f }, { 1083.25f, 3.20f, -540.25f },
	{ 1051.75f, 1.06f, -505.75f }, { 1089.25f, 0.02f, -478.75f }, { 1089.25f, 0.02f, -478.75f }, { 1063.75f, 0.26f, -424.75f },
	{ 1053.25f, 2.68f, -366.25f }, { 1051.75f, 5.78f, -307.75f }, { 1009.75f, 4.94f, -265.75f }, { 975.25f, 3.22f, -220.75f },
	{ 949.75f, 2.40f, -166.75f }, { 931.75f, 2.45f, -109.75f }, { 942.25f, 2.55f, -61.75f }, { 942.25f, 2.55f, -61.75f },
	{ 931.75f, 2.45f, -109.75f }, { 949.75f, 2.40f, -166.75f }, { 975.25f, 3.22f, -220.75f }, { 1009.75f, 4.94f, -265.75f },
	{ 1051.75f, 5.78f, -307.75f }, { 1053.25f, 2.68f, -366.25f }, { 1063.75f, 0.26f, -424.75f }, { 1089.25f, 0.02f, -478.75f },
	{ 1089.25f, 0.02f, -478.75f }, { 1048.75f, 0.51f, -508.75f }, { 1011.25f, 1.83f, -555.25f }, { 991.75f, 3.01f, -610.75f },
	{ 990.25f, 2.82f, -669.25f }, { 988.75f, 3.12f, -727.75f }, { 958.75f, 2.75f, -777.25f }, { 946.75f, 2.16f, -769.75f },
	{ 946.75f, 2.16f, -769.75f }, { 958.75f, 2.75f, -777.25f }, { 988.75f, 3.12f, -727.75f }, { 990.25f, 2.82f, -669.25f },
	{ 991.75f, 3.01f, -610.75f }, { 1011.25f, 1.83f, -555.25f }, { 1048.75f, 0.51f, -508.75f }, { 1089.25f, 0.02f, -478.75f },
	{ 694.75f, 10.60f, -232.75f }, { 699.25f, 10.61f, -225.25f }, { 699.25f, 10.61f, -225.25f }, { 694.75f, 10.60f, -232.75f },
	{ 694.75f, 10.60f, -232.75f }, { 718.75f, 10.30f, -190.75f }, { 777.25f, 7.65f, -195.25f }, { 829.75f, 5.46f, -223.75f },
	{ 859.75f, 4.15f, -274.75f }, { 903.25f, 1.15f, -315.25f }, { 960.25f, 0.78f, -333.25f }, { 1018.75f, 3.03f, -340.75f },
	{ 1047.25f, 1.51f, -388.75f }, { 1041.25f, 1.33f, -391.75f }, { 1041.25f, 1.33f, -391.75f }, { 1047.25f, 1.51f, -388.75f },
	{ 1018.75f, 3.03f, -340.75f }, { 960.25f, 0.78f, -333.25f }, { 903.25f, 1.15f, -315.25f }, { 859.75f, 4.15f, -274.75f },
	{ 829.75f, 5.46f, -223.75f }, { 777.25f, 7.65f, -195.25f }, { 718.75f, 10.30f, -190.75f }, { 694.75f, 10.60f, -232.75f },
	{ 694.75f, 10.60f, -232.75f }, { 720.25f, 10.26f, -189.25f }, { 775.75f, 8.27f, -169.75f }, { 831.25f, 5.25f, -148.75f },
	{ 873.25f, 2.49f, -106.75f }, { 925.75f, 2.22f, -81.25f }, { 942.25f, 2.55f, -61.75f }, { 942.25f, 2.55f, -61.75f },
	{ 925.75f, 2.22f, -81.25f }, { 873.25f, 2.49f, -106.75f }, { 831.25f, 5.25f, -148.75f }, { 775.75f, 8.27f, -169.75f },
	{ 720.25f, 10.26f, -189.25f }, { 694.75f, 10.60f, -232.75f }, { 694.75f, 10.60f, -232.75f }, { 637.75f, 7.19f, -246.25f },
	{ 594.25f, 3.57f, -286.75f }, { 541.75f, 0.96f, -312.25f }, { 489.25f, -0.08f, -340.75f }, { 489.25f, -0.50f, -343.75f },
	{ 489.25f, -0.50f, -343.75f }, { 489.25f, -0.08f, -340.75f }, { 541.75f, 0.96f, -312.25f }, { 594.25f, 3.57f, -286.75f },
	{ 637.75f, 7.19f, -246.25f }, { 694.75f, 10.60f, -232.75f }, { 699.25f, 10.61f, -225.25f }, { 718.75f, 10.30f, -190.75f },
	{ 777.25f, 7.65f, -195.25f }, { 829.75f, 5.46f, -223.75f }, { 859.75f, 4.15f, -274.75f }, { 903.25f, 1.15f, -315.25f },
	{ 960.25f, 0.78f, -333.25f }, { 1018.75f, 3.03f, -340.75f }, { 1047.25f, 1.51f, -388.75f }, { 1041.25f, 1.33f, -391.75f },
	{ 1041.25f, 1.33f, -391.75f }, { 1047.25f, 1.51f, -388.75f }, { 1018.75f, 3.03f, -340.75f }, { 960.25f, 0.78f, -333.25f },
	{ 903.25f, 1.15f, -315.25f }, { 859.75f, 4.15f, -274.75f }, { 829.75f, 5.46f, -223.75f }, { 777.25f, 7.65f, -195.25f },
	{ 718.75f, 10.30f, -190.75f }, { 699.25f, 10.61f, -225.25f }, { 699.25f, 10.61f, -225.25f }, { 718.75f, 10.30f, -189.25f },
	{ 774.25f, 8.32f, -171.25f }, { 829.75f, 5.36f, -148.75f }, { 871.75f, 2.53f, -108.25f }, { 924.25f, 2.22f, -82.75f },
	{ 942.25f, 2.55f, -61.75f }, { 942.25f, 2.55f, -61.75f }, { 924.25f, 2.22f, -82.75f }, { 871.75f, 2.53f, -108.25f },
	{ 829.75f, 5.36f, -148.75f }, { 774.25f, 8.32f, -171.25f }, { 718.75f, 10.30f, -189.25f }, { 699.25f, 10.61f, -225.25f },
	{ 699.25f, 10.61f, -225.25f }, { 642.25f, 7.81f, -241.75f }, { 598.75f, 3.87f, -282.25f }, { 546.25f, 1.09f, -307.75f },
	{ 493.75f, -0.05f, -334.75f }, { 489.25f, -0.50f, -343.75f }, { 489.25f, -0.50f, -343.75f }, { 493.75f, -0.05f, -334.75f },
	{ 546.25f, 1.09f, -307.75f }, { 598.75f, 3.87f, -282.25f }, { 642.25f, 7.81f, -241.75f }, { 699.25f, 10.61f, -225.25f },
	{ 1041.25f, 1.33f, -391.75f }, { 1051.75f, -0.27f, -432.25f }, { 1048.75f, -0.68f, -490.75f }, { 1074.25f, 2.84f, -540.25f },
	{ 1132.75f, 5.69f, -547.75f }, { 1167.25f, 8.35f, -595.75f }, { 1167.25f, 10.40f, -655.75f }, { 1167.25f, 10.86f, -667.75f },
	{ 1167.25f, 10.86f, -667.75f }, { 1167.25f, 10.40f, -655.75f }, { 1167.25f, 8.35f, -595.75f }, { 1132.75f, 5.69f, -547.75f },
	{ 1074.25f, 2.84f, -540.25f }, { 1048.75f, -0.68f, -490.75f }, { 1051.75f, -0.27f, -432.25f }, { 1041.25f, 1.33f, -391.75f },
	{ 1041.25f, 1.33f, -391.75f }, { 1048.75f, 1.84f, -378.25f }, { 1057.75f, 5.02f, -319.75f }, { 1018.75f, 5.32f, -274.75f },
	{ 978.25f, 3.39f, -231.25f }, { 949.75f, 2.37f, -178.75f }, { 933.25f, 2.88f, -121.75f }, { 940.75f, 2.54f, -69.25f },
	{ 942.25f, 2.55f, -61.75f }, { 942.25f, 2.55f, -61.75f }, { 940.75f, 2.54f, -69.25f }, { 933.25f, 2.88f, -121.75f },
	{ 949.75f, 2.37f, -178.75f }, { 978.25f, 3.39f, -231.25f }, { 1018.75f, 5.32f, -274.75f }, { 1057.75f, 5.02f, -319.75f },
	{ 1048.75f, 1.84f, -378.25f }, { 1041.25f, 1.33f, -391.75f }, { 1167.25f, 10.86f, -667.75f }, { 1132.75f, 9.89f, -658.75f },
	{ 1080.25f, 9.02f, -687.25f }, { 1026.25f, 6.78f, -712.75f }, { 982.75f, 3.35f, -753.25f }, { 951.25f, 2.40f, -777.25f },
	{ 946.75f, 2.16f, -769.75f }, { 946.75f, 2.16f, -769.75f }, { 951.25f, 2.40f, -777.25f }, { 982.75f, 3.35f, -753.25f },
	{ 1026.25f, 6.78f, -712.75f }, { 1080.25f, 9.02f, -687.25f }, { 1132.75f, 9.89f, -658.75f }, { 1167.25f, 10.86f, -667.75f },
	{ 544.75f, 3.46f, -742.75f }, { 582.25f, 1.90f, -735.25f }, { 640.75f, 2.35f, -723.25f }, { 700.75f, 2.00f, -723.25f },
	{ 756.25f, 2.00f, -744.25f }, { 814.75f, 2.00f, -753.25f }, { 871.75f, 2.00f, -768.25f }, { 930.25f, 2.04f, -780.25f },
	{ 946.75f, 2.17f, -771.25f }, { 946.75f, 2.16f, -769.75f }, { 946.75f, 2.16f, -769.75f }, { 946.75f, 2.17f, -771.25f },
	{ 930.25f, 2.04f, -780.25f }, { 871.75f, 2.00f, -768.25f }, { 814.75f, 2.00f, -753.25f }, { 756.25f, 2.00f, -744.25f },
	{ 700.75f, 2.00f, -723.25f }, { 640.75f, 2.35f, -723.25f }, { 582.25f, 1.90f, -735.25f }, { 544.75f, 3.46f, -742.75f },
	{ 544.75f, 3.46f, -742.75f }, { 528.25f, 6.75f, -756.25f }, { 495.25f, 1.80f, -706.75f }, { 495.25f, 1.82f, -646.75f },
	{ 489.25f, 2.72f, -588.25f }, { 489.25f, 1.98f, -528.25f }, { 489.25f, 1.67f, -468.25f }, { 477.25f, 0.55f, -409.75f },
	{ 472.75f, -0.64f, -351.25f }, { 489.25f, -0.07f, -342.25f }, { 489.25f, -0.50f, -343.75f }, { 489.25f, -0.50f, -343.75f },
	{ 489.25f, -0.07f, -342.25f }, { 472.75f, -0.64f, -351.25f }, { 477.25f, 0.55f, -409.75f }, { 489.25f, 1.67f, -468.25f },
	{ 489.25f, 1.98f, -528.25f }, { 489.25f, 2.72f, -588.25f }, { 495.25f, 1.82f, -646.75f }, { 495.25f, 1.80f, -706.75f },
	{ 528.25f, 6.75f, -756.25f }, { 544.75f, 3.46f, -742.75f }, { 489.25f, -0.50f, -343.75f }, { 487.75f, -0.09f, -342.25f },
	{ 478.75f, -0.73f, -343.75f }, { 421.75f, 0.34f, -358.75f }, { 403.75f, 0.72f, -342.25f }, { 391.75f, 0.62f, -330.25f },
	// Prin mijlocul portii pana in fata garzilor, apoi inapoi pe acelasi drum.
	{ 368.0f, 0.0f, -330.0f }, { 368.0f, 0.0f, -330.0f },
	{ 391.75f, 0.62f, -330.25f }, { 403.75f, 0.72f, -342.25f }, { 421.75f, 0.34f, -358.75f }, { 478.75f, -0.73f, -343.75f },
	{ 487.75f, -0.09f, -342.25f }, { 489.25f, -0.50f, -343.75f },
};
static const Traseu traseeSat[] = {
	{ 0, 1, 0, 2 },
	{ 1, 0, 2, 2 },
	{ 0, 2, 4, 8 },
	{ 2, 0, 12, 8 },
	{ 0, 12, 20, 7 },
	{ 12, 0, 27, 7 },
	{ 0, 13, 34, 5 },
	{ 13, 0, 39, 5 },
	{ 0, 14, 44, 13 },
	{ 14, 0, 57, 13 },
	{ 1, 2, 70, 8 },
	{ 2, 1, 78, 8 },
	{ 1, 12, 86, 7 },
	{ 12, 1, 93, 7 },
	{ 1, 13, 100, 5 },
	{ 13, 1, 105, 5 },
	{ 2, 3, 110, 2 },
	{ 3, 2, 112, 2 },
	{ 2, 9, 114, 3 },
	{ 9, 2, 117, 3 },
	{ 2, 10, 120, 6 },
	{ 10, 2, 126, 6 },
	{ 2, 13, 132, 8 },
	{ 13, 2, 140, 8 },
	{ 3, 9, 148, 3 },
	{ 9, 3, 151, 3 },
	{ 3, 10, 154, 6 },
	{ 10, 3, 160, 6 },
	{ 3, 11, 166, 9 },
	{ 11, 3, 175, 9 },
	{ 3, 13, 184, 8 },
	{ 13, 3, 192, 8 },
	{ 4, 5, 200, 2 },
	{ 5, 4, 202, 2 },
	{ 4, 9, 204, 10 },
	{ 9, 4, 214, 10 },
	{ 4, 11, 224, 7 },
	{ 11, 4, 231, 7 },
	{ 4, 14, 238, 6 },
	{ 14, 4, 244, 6 },
	{ 5, 9, 250, 10 },
	{ 9, 5, 260, 10 },
	{ 5, 11, 270, 7 },
	{ 11, 5, 277, 7 },
	{ 5, 14, 284, 6 },
	{ 14, 5, 290, 6 },
	{ 9, 10, 296, 8 },
	{ 10, 9, 304, 8 },
	{ 9, 11, 312, 9 },
	{ 11, 9, 321, 9 },
	{ 10, 13, 330, 7 },
	{ 13, 10, 337, 7 },
	{ 12, 13, 344, 10 },
	{ 13, 12, 354, 10 },
	{ 12, 14, 364, 11 },
	{ 14, 12, 375, 11 },
	{ 14, POARTA, 386, 7 },
	{ POARTA, 14, 393, 7 },
};
const int NR_TRASEE_SAT = sizeof(traseeSat) / sizeof(traseeSat[0]);

// ---- patrulele de stormtrooperi din baza: fiecare patrula (2 soldati) merge dus-intors pe un traseu ----
// traseele sunt calculate dinainte pe o grila, ca sa ocoleasca peretii si obiectele bazei
static const PunctTraseu punctePatrule[] = {
	{ 351.00f, 0.11f, -459.00f }, { 291.00f, 0.00f, -423.00f }, { 291.00f, 0.00f, -343.00f }, { 307.00f, 0.00f, -265.00f },
	{ 315.00f, 0.00f, -187.00f }, { 341.00f, -0.46f, -113.00f }, { 345.00f, -0.79f, -109.00f },
	{ -343.00f, 0.13f, 25.00f }, { -263.00f, 0.00f, 25.00f }, { -183.00f, 0.00f, 25.00f }, { -103.00f, 0.00f, 25.00f },
	{ -25.00f, 0.00f, 33.00f }, { 55.00f, 0.00f, 33.00f }, { 135.00f, 0.00f, 33.00f }, { 215.00f, 0.00f, 33.00f },
	{ 251.00f, -0.50f, 41.00f }, { -199.00f, 0.00f, -419.00f }, { -119.00f, 0.00f, -419.00f }, { -43.00f, 0.00f, -399.00f },
	{ 37.00f, 0.00f, -399.00f }, { 113.00f, 0.00f, -419.00f }, { 193.00f, 0.00f, -419.00f }, { 251.00f, 0.00f, -419.00f },
	{ -319.00f, 0.00f, -367.00f }, { -319.00f, 8.70f, -287.00f }, { -327.00f, 28.18f, -209.00f }, { -319.00f, 32.91f, -131.00f },
	{ -319.00f, 5.94f, -51.00f }, { -319.00f, 0.90f, 1.00f }, { -471.00f, 0.91f, -443.00f }, { -391.00f, 0.91f, -443.00f },
	{ -337.00f, 0.91f, -443.00f }, { 1.00f, 0.11f, -389.00f }, { 1.00f, 1.26f, -309.00f }, { 35.00f, 1.31f, -237.00f },
	{ 47.00f, 1.26f, -159.00f }, { 67.00f, 0.00f, -111.00f }, { 83.00f, 0.00f, -43.00f }, { 35.00f, 0.00f, 19.00f },
	{ 1.00f, 0.00f, 41.00f },
	// In spatele locului din care se vede duelul, pe partea libera a platoului.
	{ -26, 0, 48 }, { 26, 0, 48 }, { 30, 0, 52 }, { 30, 0, 57 },
	{ 26, 0, 61 }, { -26, 0, 61 }, { -30, 0, 57 }, { -30, 0, 52 }, { -26, 0, 48 },
};
struct Patrula { int inceput, nrPuncte; bool circuit = false; };
static const Patrula patrule[] = {
	{ 0, 7 },
	{ 7, 9 },
	{ 16, 7 },
	{ 23, 6 },
	{ 29, 3 },
	{ 32, 8 },
	{ 40, 9, true },
};
const int NR_PATRULE = sizeof(patrule) / sizeof(patrule[0]);

// ---- AT-ST-urile care merg prin baza: dus-intors pe cate un traseu (calculat cu loc liber larg in jur) ----
static const PunctTraseu puncteATST[] = {
	{ 241.00f, 0.00f, -379.00f }, { 241.00f, 0.00f, -299.00f }, { 239.00f, 0.00f, -221.00f }, { 241.00f, 0.00f, -143.00f }, { 241.00f, 0.00f, -63.00f }, { 241.00f, 0.00f, -39.00f },
	{ 151.00f, 0.31f, -469.00f }, { 71.00f, 0.04f, -469.00f }, { -9.00f, 0.11f, -469.00f }, { -89.00f, 0.06f, -469.00f }, { -119.00f, 0.50f, -469.00f },
	{ -300.00f, 15.43f, -255.00f }, { -300.00f, 22.78f, -225.00f }, { -300.00f, 25.79f, -195.00f }, { -300.00f, 29.37f, -165.00f }, { -300.00f, 30.05f, -145.00f },
};
static const Patrula traseeATST[] = {
	{ 0, 6 },
	{ 6, 5 },
	{ 11, 5 },
};
const int NR_ATST_MERGATOARE = sizeof(traseeATST) / sizeof(traseeATST[0]);

// ---- geamurile din baza (sticla transparenta in golurile ferestrelor) ----
// x, y, z = mijlocul de jos al geamului; unghi = rotatia in jurul lui Y; latime x inaltime = marimea ferestrei
struct Geam { float x, y, z, unghi, latime, inaltime; };
static const Geam geamuri[] = {
	{   -0.20f,  43.40f, -696.00f,   0.0f,  52.80f,  8.70f },   // main control
	{  265.75f, -42.50f, -580.80f,   0.0f,  31.70f,  7.10f },   // camera tehnica (generatoarele)
	{ -432.70f,  31.70f, -604.40f,   0.0f,  17.80f,  3.90f },   // sala de operatii C2, fereastra nord
	{ -432.70f,  31.70f, -581.10f,   0.0f,  17.80f,  3.90f },   // sala de operatii C2, fereastra sud
};
const int NR_GEAMURI = sizeof(geamuri) / sizeof(geamuri[0]);
