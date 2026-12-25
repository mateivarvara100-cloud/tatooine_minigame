#version 410 core

in vec3 fPos;
in vec3 fNormal;
in vec2 passTexture;
in vec4 fPosLumina0;
in vec4 fPosLumina1;

out vec4 fragmentColour;

uniform sampler2D diffuseTexture; // Harta difuza (map_Kd din MTL), culoarea obiectului
uniform sampler2D shadowMap0;    // Harta de adancime pentru umbrele apropiate
uniform sampler2D shadowMap1;    // Harta de adancime pentru umbrele extinse

uniform int inSala; //utilizarea luminii interioare a cantinei
uniform sampler2D umbreCantina; // cele 8 vederi de adancime ale lampilor sunt grupate intr-o textura
uniform mat4 vedereLampi[8]; // cele 8 matrici de transformare in spatiul lampilor

uniform int iluminare;          // 1 = lumini + umbre, 0 = doar textura (ca inainte)
uniform int fixLumina;          // 1 = obiectul isi da singur lumina (cer, sabie): fara umbrire
uniform int umbre;              // 1 = umbre active
uniform int lanterna;
uniform vec3 lanternaDir;
uniform vec3 pozCamera;			// poz globala a camerei

// lumina lunii (directionala) + lumina ambientala a noptii
uniform vec3 dirLuna;           // directia in care merge lumina
uniform vec3 culoareLuna;
uniform vec3 ambient;

// lumini punctuale (lampile bazei, cantina etc.) - cele mai apropiate de camera
#define MAX_LUMINI 8
uniform int nrLumini;
uniform vec3 luminaPoz[MAX_LUMINI];
uniform vec3 luminaCul[MAX_LUMINI];
uniform float luminaRaza[MAX_LUMINI];

// usile imperiale: jumatatile care gliseaza se taie la marginea tocului (fragment discard)
uniform int usaClip;
uniform mat4 usaInv;            // lume -> coordonatele usii (tocul e |x| <= 0.5)

// ceata (tasta F): cu cat fragmentul e mai departe de camera, cu atat culoarea lui se amesteca mai mult cu culoarea cetii
uniform int ceata;
uniform float densitateCeata;
uniform vec3 culoareCeata;

uniform int esteGeam;            // 1 = desenam un geam: fragmentul e transparent
uniform int flatShading;         // 1 = flat (o singura normala pe triunghi), 0 = smooth

vec3 aplicaCeata(vec3 culoare)
{
    if (ceata == 0) return culoare;
    float d = length(pozCamera - fPos);
    float f = exp(-pow(d * densitateCeata, 2.0));   // 1 = aproape (fara ceata), 0 = departe (doar ceata)
    return mix(culoareCeata, culoare, f);
}

// PCF 3x3: media a 9 comparatii de adancime -> margini moi
float pcf(sampler2D harta, vec3 c, float bias)
{
    vec2 texel = 1.0 / vec2(textureSize(harta, 0));
    float s = 0.0;
    for (int x = -1; x <= 1; x++)
        for (int y = -1; y <= 1; y++) {
            float d = texture(harta, c.xy + vec2(x, y) * texel).r;
            s += (c.z - bias > d) ? 1.0 : 0.0;
        }
    return s / 9.0;
}

float calculeazaUmbra(vec3 N, vec3 L)
{
    float panta = 1.0 - max(dot(N, L), 0.0);
    vec3 c0 = fPosLumina0.xyz / fPosLumina0.w * 0.5 + 0.5;
    if (c0.z < 1.0 && c0.x > 0.02 && c0.x < 0.98 && c0.y > 0.02 && c0.y < 0.98)
        return pcf(shadowMap0, c0, 0.00003 + 0.00006 * panta);
    vec3 c1 = fPosLumina1.xyz / fPosLumina1.w * 0.5 + 0.5;
    if (c1.z < 1.0 && c1.x > 0.0 && c1.x < 1.0 && c1.y > 0.0 && c1.y < 1.0)
        return pcf(shadowMap1, c1, 0.0001 + 0.0002 * panta);
    return 0.0;
}

// proiectam punctul in vederea lampii si comparam adancimile
// Cele 8 patrate din textura sunt asezate pe 4 coloane si 2 randuri
float vizibilDinLampa(int i, vec3 N, vec3 L) {
    vec4 p = vedereLampi[i] * vec4(fPos, 1.0);
    if (p.w < 0.4) return 0.0;
    vec3 c = p.xyz / p.w * 0.5 + 0.5;
    float margine = min(min(c.x, 1.0-c.x), min(c.y, 1.0-c.y));
    if (margine < 0.004) return 0.0;
    c.xy = (c.xy + vec2(i % 4, i / 4)) / vec2(4, 2);
    float bias = 0.0012 + 0.003 * (1.0 - max(dot(N, L), 0.0));
    return smoothstep(0.004, 0.085, margine) * (1.0 - pcf(umbreCantina, c, bias));
}

void main() {
    if (usaClip == 1) {
        vec3 l = (usaInv * vec4(fPos, 1.0)).xyz;
        if (abs(l.x) > 0.5) discard;
    }
    vec4 tex = texture(diffuseTexture, passTexture); // Citim culoarea din harta difuza la coordonatele UV interpolate.
    if (iluminare == 0 || fixLumina == 1) {
        fragmentColour = vec4(aplicaCeata(tex.rgb), tex.a);
        return;
    }
    vec3 N = normalize(fNormal);
    // flat: normala triunghiului din derivatele pozitiei (aceeasi in tot triunghiul)
    if (flatShading == 1) N = normalize(cross(dFdx(fPos), dFdy(fPos)));
    vec3 V = normalize(pozCamera - fPos);
    // fete vazute din spate (pereti dubli): intoarcem normala. Ne uitam la fata adevarata a triunghiului
    // (din derivatele pozitiei), nu la normala netezita: pe terenul in panta normala netezita poate fi
    // inclinata departe de camera si atunci nisipul ar iesi intunecat, ca in umbra.
    vec3 fata = normalize(cross(dFdx(fPos), dFdy(fPos)));
    if (dot(fata, V) < 0.0) fata = -fata;  // fata triunghiului spre camera
    if (dot(N, fata) < 0.0) N = -N;

    // ---- luna (Blinn-Phong) ----
    vec3 L = normalize(-dirLuna);
    float dif = max(dot(N, L), 0.0);
    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), 32.0) * 0.15; // Blinn-Phong fara Specular Map. Pentru luna, exponentul este 32 si intensitatea 0.15.
    bool interior = inSala == 1 && fPos.x > 484.1 && fPos.x < 575.9 &&
                    fPos.z > -399.7 && fPos.z < -348.4 && fPos.y < 12.95;
    float u = (!interior && umbre == 1) ? calculeazaUmbra(N, L) : 0.0;
    vec3 lumina = ambient + (1.0 - u) * culoareLuna * dif;
    vec3 speculara = (1.0 - u) * culoareLuna * spec;

    if (interior) {
        // Peretii inchid sala fata de luna. Lumina calda de fond pastreaza detaliile din umbra.
        lumina = vec3(0.97, 0.87, 0.78);
        speculara = vec3(0.0);
    }

    // atenuare constanta, liniara si patratica pentru fiecare lampa
    for (int i = 0; i < nrLumini; i++) {
        vec3 dl = luminaPoz[i] - fPos;
        float d = length(dl);
        vec3 Lp = dl / max(d, 0.0001);
        // Raza stabileste scara distantei, fara o taiere brusca la d = r.
        float r = luminaRaza[i];
        float constant = 1.0;
        float linear = 1.0 / r;
        float quadratic = 12.0 / (r * r);
        float a = 1.0 / (constant + linear * d + quadratic * (d * d));
        if (interior && umbre == 1)
            a *= 0.12 + 0.88 * vizibilDinLampa(i, N, Lp);
        float dp = max(dot(N, Lp), 0.0) * 0.7 + 0.3;     // si fetele laterale primesc putina lumina
        lumina += luminaCul[i] * a * dp;
        vec3 Hp = normalize(Lp + V);
        speculara += luminaCul[i] * a * pow(max(dot(N, Hp), 0.0), 48.0) * 0.25;
    }

    // ---- lanterna: con de lumina in jurul directiei privirii, cu margine moale ----
    if (lanterna == 1) {
        vec3 dl = pozCamera - fPos;
        float d = length(dl);
        vec3 Ls = dl / max(d, 0.0001);
        float cosUnghi = dot(-Ls, normalize(lanternaDir));   // cat de aproape e fragmentul de axa lanternei
        float con = smoothstep(0.90, 0.97, cosUnghi);        // in afara conului 0, in mijloc 1
        float a = max(0.0, 1.0 - d / 150.0);                 // lumina scade cu distanta
        lumina += vec3(1.0, 0.95, 0.85) * 1.5 * con * a * max(dot(N, Ls), 0.0);
    }

    float alfa = (esteGeam == 1) ? 0.3 : tex.a;   // geamul lasa sa treaca 70% din ce e in spate
    // Harta difuza coloreaza lumina ambientala si difuza. Adaugam separat reflexiile speculare.
    fragmentColour = vec4(aplicaCeata(tex.rgb * lumina + speculara), alfa);
}
