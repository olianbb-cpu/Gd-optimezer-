#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/CCCircleWave.hpp>
#include <Geode/modify/CCLightFlash.hpp>

using namespace geode::prelude;

static bool option(char const* key) {
    return Mod::get()->getSettingValue<bool>(key);
}

// Particulas: no se dibujan mientras juegas
class $modify(CCParticleSystemQuad) {
    void draw() {
        if (PlayLayer::get() && option("no-particles")) return;
        CCParticleSystemQuad::draw();
    }
};

// Brillo: no se crea al cargar el nivel
class $modify(GameObject) {
    void addGlow(gd::string frame) {
        if (PlayLayer::get() && option("no-glow")) return;
        GameObject::addGlow(frame);
    }
};

// Temblor de camara
class $modify(GJBaseGameLayer) {
    void shakeCamera(float duration, float strength, float interval) {
        if (option("no-shake")) return;
        GJBaseGameLayer::shakeCamera(duration, strength, interval);
    }
};

// Ondas circulares
class $modify(CCCircleWave) {
    void draw() {
        if (PlayLayer::get() && option("no-effects")) return;
        CCCircleWave::draw();
    }
};

// Destellos de luz
class $modify(CCLightFlash) {
    void playEffect(CCPoint position, ccColor3B color, float a, float b, float c, float d,
        float e, float f, float g, float h, float i, float j, float k, float l, float m,
        float n, int count, bool circle, bool screen, float delay) {
        CCLightFlash::playEffect(position, color, a, b, c, d, e, f, g, h, i, j, k, l, m,
            n, count, circle, screen, delay);
        if (PlayLayer::get() && option("no-effects")) this->setVisible(false);
    }
};
