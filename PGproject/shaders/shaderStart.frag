#version 410 core

in vec3 fPos;
in vec3 fNormal;
in vec2 passTexture;
in vec4 fPosLumina0;
in vec4 fPosLumina1;

out vec4 fragmentColour;

uniform sampler2D diffuseTexture;
uniform sampler2D shadowMap0;
uniform sampler2D shadowMap1;

uniform int inSala;
uniform sampler2D umbreCantina;
uniform mat4 vedereLampi[8];

uniform int iluminare;
uniform int fixLumina;
uniform int umbre;
uniform int lanterna;
uniform vec3 lanternaDir;
uniform vec3 pozCamera;

uniform vec3 dirLuna;
uniform vec3 culoareLuna;
uniform vec3 ambient;

#define MAX_LUMINI 8
uniform int nrLumini;
uniform vec3 luminaPoz[MAX_LUMINI];
uniform vec3 luminaCul[MAX_LUMINI];
uniform float luminaRaza[MAX_LUMINI];

uniform int usaClip;
uniform mat4 usaInv;

uniform int ceata;
uniform float densitateCeata;
uniform vec3 culoareCeata;
uniform float furtuna;
uniform vec3 drumVant;
uniform float stralucire;

uniform int esteGeam;
uniform int flatShading;

float zgomot(vec2 p)
{
    vec2 i = floor(p), f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    vec4 h = fract(sin(vec4(dot(i, vec2(127.1, 311.7)), dot(i + vec2(1, 0), vec2(127.1, 311.7)),
        dot(i + vec2(0, 1), vec2(127.1, 311.7)), dot(i + vec2(1, 1), vec2(127.1, 311.7)))) * 43758.5453);
    return mix(mix(h.x, h.y, f.x), mix(h.z, h.w, f.x), f.y);
}

vec3 aplicaFurtuna(vec3 culoare)
{
    vec3 raza = fPos - pozCamera;
    float d = length(raza);
    float dens = 0.0;
    for (int i = 0; i < 4; i++) {
        vec3 p = pozCamera + raza * ((float(i) + 0.5) / 4.0);
        vec2 q = (p.xz - drumVant.xz * 0.6) * 0.035;
        dens += (0.35 + 1.3 * zgomot(q + p.y * 0.02)) * max(exp(-max(p.y, 0.0) / 60.0), 0.12);
    }
    float f = exp(-pow(d * furtuna * dens * 0.25, 1.6));
    vec3 dir = raza / max(d, 0.0001);
    float val = 0.88 + 0.24 * zgomot(dir.xz * 5.0 + dir.y * 3.0 - drumVant.xz * 0.012);
    return mix(culoareCeata * val, culoare, f);
}

vec3 aplicaCeata(vec3 culoare)
{
    if (furtuna > 0.0) return aplicaFurtuna(culoare);
    if (ceata == 0) return culoare;
    float d = length(pozCamera - fPos);
    float f = exp(-pow(d * densitateCeata, 2.0));
    return mix(culoareCeata, culoare, f);
}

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
    vec4 tex = texture(diffuseTexture, passTexture);
    if (iluminare == 0 || fixLumina == 1) {
        fragmentColour = vec4(aplicaCeata(tex.rgb * stralucire), tex.a);
        return;
    }
    vec3 N = normalize(fNormal);
    if (flatShading == 1) N = normalize(cross(dFdx(fPos), dFdy(fPos)));
    vec3 V = normalize(pozCamera - fPos);
    vec3 fata = normalize(cross(dFdx(fPos), dFdy(fPos)));
    if (dot(fata, V) < 0.0) fata = -fata;
    if (dot(N, fata) < 0.0) N = -N;

    vec3 L = normalize(-dirLuna);
    float dif = max(dot(N, L), 0.0);
    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), 32.0) * 0.15;
    bool interior = inSala == 1 && fPos.x > 484.1 && fPos.x < 575.9 &&
                    fPos.z > -399.7 && fPos.z < -348.4 && fPos.y < 12.95;
    float u = (!interior && umbre == 1) ? calculeazaUmbra(N, L) : 0.0;
    vec3 lumina = ambient + (1.0 - u) * culoareLuna * dif;
    vec3 speculara = (1.0 - u) * culoareLuna * spec;

    if (interior) {
        lumina = vec3(0.97, 0.87, 0.78);
        speculara = vec3(0.0);
    }

    for (int i = 0; i < nrLumini; i++) {
        vec3 dl = luminaPoz[i] - fPos;
        float d = length(dl);
        vec3 Lp = dl / max(d, 0.0001);
        float r = luminaRaza[i];
        float constant = 1.0;
        float linear = 1.0 / r;
        float quadratic = 12.0 / (r * r);
        float a = 1.0 / (constant + linear * d + quadratic * (d * d));
        if (interior && umbre == 1)
            a *= 0.12 + 0.88 * vizibilDinLampa(i, N, Lp);
        float dp = max(dot(N, Lp), 0.0) * 0.7 + 0.3;
        lumina += luminaCul[i] * a * dp;
        vec3 Hp = normalize(Lp + V);
        speculara += luminaCul[i] * a * pow(max(dot(N, Hp), 0.0), 48.0) * 0.25;
    }

    if (lanterna == 1) {
        vec3 dl = pozCamera - fPos;
        float d = length(dl);
        vec3 Ls = dl / max(d, 0.0001);
        float cosUnghi = dot(-Ls, normalize(lanternaDir));
        float con = smoothstep(0.90, 0.97, cosUnghi);
        float a = max(0.0, 1.0 - d / 150.0);
        lumina += vec3(1.0, 0.95, 0.85) * 1.5 * con * a * max(dot(N, Ls), 0.0);
    }

    float alfa = (esteGeam == 1) ? 0.3 : tex.a;
    fragmentColour = vec4(aplicaCeata(tex.rgb * lumina + speculara), alfa);
}
