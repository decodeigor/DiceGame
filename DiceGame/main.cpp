#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <cmath>

enum class Screen { Menu, ModeSelect, Settings, Game };
enum class Mode { None, VsComputer, VsFriend };

void drawGrid(sf::RenderWindow& w, sf::Vector2u size) {
    for (int i = 0;i < 40;i++) {
        sf::RectangleShape l({ float(size.x),1 });
        l.setPosition({ 0,float(i * 40) });
        l.setFillColor(sf::Color(255, 255, 255, 8));
        w.draw(l);
    }
    for (int i = 0;i < 50;i++) {
        sf::RectangleShape l({ 1,float(size.y) });
        l.setPosition({ float(i * 40),0 });
        l.setFillColor(sf::Color(255, 255, 255, 8));
        w.draw(l);
    }
}

void drawBtn(sf::RenderWindow& w, sf::Vector2f pos, sf::Vector2f size,
    sf::Text& txt, sf::Color col, bool selected = false) {
    sf::Color gc = selected ? sf::Color(50, 255, 140) : col;
    for (int i = 4;i >= 1;i--) {
        sf::RectangleShape g({ size.x + i * 5.f,size.y + i * 5.f });
        g.setPosition({ pos.x - i * 2.5f,pos.y - i * 2.5f });
        g.setFillColor(sf::Color::Transparent);
        g.setOutlineThickness(1);
        g.setOutlineColor(sf::Color(gc.r, gc.g, gc.b, 50 / i));
        w.draw(g);
    }
    sf::RectangleShape btn(size);
    btn.setPosition(pos);
    btn.setFillColor(sf::Color(10, 10, 25, 220));
    btn.setOutlineThickness(2);
    btn.setOutlineColor(gc);
    w.draw(btn);
    w.draw(txt);
}

void drawDice(sf::RenderWindow& w, int number, sf::Vector2f pos, float shakeX = 0) {
    float x = pos.x + shakeX, y = pos.y;
    for (int i = 5;i >= 1;i--) {
        sf::RectangleShape g({ 150.f + i * 4,150.f + i * 4 });
        g.setPosition({ x - i * 2.f,y - i * 2.f });
        g.setFillColor(sf::Color::Transparent);
        g.setOutlineThickness(2);
        g.setOutlineColor(sf::Color(180, 180, 255, 50 / i));
        w.draw(g);
    }
    sf::RectangleShape body({ 150,150 });
    body.setPosition({ x,y });
    body.setFillColor(sf::Color(18, 18, 35, 230));
    body.setOutlineColor(sf::Color(220, 220, 255));
    body.setOutlineThickness(2);
    w.draw(body);

    std::vector<sf::Vector2f> dots;
    if (number == 1) dots = { {x + 63,y + 63} };
    if (number == 2) dots = { {x + 30,y + 30},{x + 96,y + 96} };
    if (number == 3) dots = { {x + 30,y + 30},{x + 63,y + 63},{x + 96,y + 96} };
    if (number == 4) dots = { {x + 30,y + 30},{x + 96,y + 30},{x + 30,y + 96},{x + 96,y + 96} };
    if (number == 5) dots = { {x + 30,y + 30},{x + 96,y + 30},{x + 63,y + 63},{x + 30,y + 96},{x + 96,y + 96} };
    if (number == 6) dots = { {x + 30,y + 20},{x + 96,y + 20},{x + 30,y + 63},{x + 96,y + 63},{x + 30,y + 106},{x + 96,y + 106} };

    for (auto& d : dots) {
        for (int i = 3;i >= 1;i--) {
            sf::CircleShape g(12 + i * 2);
            g.setPosition({ d.x - i * 2.f,d.y - i * 2.f });
            g.setFillColor(sf::Color(100, 180, 255, 40 / i));
            w.draw(g);
        }
        sf::CircleShape dot(12);
        dot.setFillColor(sf::Color(140, 200, 255));
        dot.setPosition(d);
        w.draw(dot);
    }
}

void drawHearts(sf::RenderWindow& w, int lives, float cx, float y = 70) {
    for (int i = 0;i < 3;i++) {
        float x = cx + i * 50;
        sf::Color col = (i < lives) ? sf::Color(255, 50, 100) : sf::Color(60, 60, 80);
        if (i < lives) {
            for (int g = 3;g >= 1;g--) {
                sf::CircleShape gc(13 + g * 2);
                gc.setPosition({ x - g * 2.f,y - g * 2.f });
                gc.setFillColor(sf::Color(255, 50, 100, 30 / g));
                w.draw(gc);
            }
        }
        sf::CircleShape c1(13), c2(13);
        c1.setPosition({ x,y }); c1.setFillColor(col);
        c2.setPosition({ x + 13,y }); c2.setFillColor(col);
        w.draw(c1); w.draw(c2);
        sf::ConvexShape tri;
        tri.setPointCount(3);
        tri.setPoint(0, { x,y + 18 });
        tri.setPoint(1, { x + 26,y + 18 });
        tri.setPoint(2, { x + 13,y + 36 });
        tri.setFillColor(col);
        w.draw(tri);
    }
}

void drawSlider(sf::RenderWindow& w, sf::Vector2f pos, float width, float value,
    sf::Color col, sf::Text& label) {
    sf::RectangleShape track({ width,4 });
    track.setPosition({ pos.x,pos.y + 12 });
    track.setFillColor(sf::Color(60, 60, 80));
    w.draw(track);
    sf::RectangleShape fill({ width * value,4 });
    fill.setPosition({ pos.x,pos.y + 12 });
    fill.setFillColor(col);
    w.draw(fill);
    sf::CircleShape handle(12);
    handle.setPosition({ pos.x + width * value - 12,pos.y });
    handle.setFillColor(col);
    for (int i = 3;i >= 1;i--) {
        sf::CircleShape g(12 + i * 2);
        g.setPosition({ pos.x + width * value - 12 - i * 2.f,pos.y - i * 2.f });
        g.setFillColor(sf::Color(col.r, col.g, col.b, 40 / i));
        w.draw(g);
    }
    w.draw(handle);
    w.draw(label);
}

// Темний overlay для читабельності тексту поверх фону
void drawOverlay(sf::RenderWindow& w, float W, float H, uint8_t alpha = 120) {
    sf::RectangleShape ov(sf::Vector2f(W, H));
    ov.setFillColor(sf::Color(0, 0, 0, alpha));
    w.draw(ov);
}

int main() {
    std::srand(std::time(nullptr));

    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(desktop, "Dice Game", sf::State::Fullscreen);
    window.setFramerateLimit(60);

    float W = desktop.size.x, H = desktop.size.y, cx = W / 2;

    sf::Texture bgTexture;
    bool hasBg = bgTexture.loadFromFile("background.jpeg");
    sf::Sprite bgSprite(bgTexture);
    if (hasBg) {
        float scaleX = W / bgTexture.getSize().x;
        float scaleY = H / bgTexture.getSize().y;
        bgSprite.setScale({ scaleX,scaleY });
    }

    sf::Font font;
    font.openFromFile("DejaVuSans.ttf");

    sf::SoundBuffer clickBuf;
    bool hasClick = clickBuf.loadFromFile("click.wav");
    sf::Sound clickSound(clickBuf);

    sf::Music music;
    bool hasMusic = music.openFromFile("music.wav");
    if (hasMusic) { music.setLooping(true); music.play(); }

    float clickVol = 1.0f, musicVol = 0.5f;
    if (hasMusic) music.setVolume(musicVol * 100);

    auto playClick = [&]() {
        if (hasClick) { clickSound.setVolume(clickVol * 100); clickSound.play(); }
        };

    sf::Color bgCol(8, 8, 20);
    sf::Color neonBlue(60, 140, 255);
    sf::Color neonGreen(50, 255, 140);
    sf::Color neonPink(255, 50, 150);
    sf::Color neonYellow(255, 220, 30);
    sf::Color neonPurple(180, 50, 255);

    Screen screen = Screen::Menu;
    Mode   mode = Mode::None;

    int diceValue = 1, animDice = 1;
    int score1 = 0, score2 = 0;
    int lives1 = 3, lives2 = 3;
    int bet1 = 0, bet2 = 0;
    int sel1 = 0, sel2 = 0;
    bool betMade1 = false, betMade2 = false;
    bool animating = false;
    float animTimer = 0, shakeX = 0;
    int round = 1;
    bool gameOver = false;
    sf::Clock clk;

    // ---- МЕНЮ ----
    sf::Text menuTitle(font, "DICE GAME", 72);
    menuTitle.setFillColor(neonYellow);
    menuTitle.setPosition({ cx - menuTitle.getLocalBounds().size.x / 2, H * 0.12f });

    sf::Text menuSub(font, "Neon Casino  v1.0", 28);
    menuSub.setFillColor(neonPurple);
    menuSub.setPosition({ cx - menuSub.getLocalBounds().size.x / 2, H * 0.25f });

    sf::Text menuHint(font, "Press ESC to exit anytime", 18);
    menuHint.setFillColor(sf::Color(120, 120, 140));
    menuHint.setPosition({ cx - menuHint.getLocalBounds().size.x / 2, H * 0.92f });

    sf::Vector2f btnW = { 280,60 };

    sf::Text tStart(font, "PLAY GAME", 32); tStart.setFillColor(sf::Color::White);
    sf::Vector2f btnStart = { cx - btnW.x / 2, H * 0.40f };
    tStart.setPosition({ btnStart.x + 50, btnStart.y + 14 });

    sf::Text tSettings(font, "SETTINGS", 32); tSettings.setFillColor(sf::Color::White);
    sf::Vector2f btnSettingsPos = { cx - btnW.x / 2, H * 0.52f };
    tSettings.setPosition({ btnSettingsPos.x + 55, btnSettingsPos.y + 14 });

    sf::Text tExit(font, "EXIT", 32); tExit.setFillColor(sf::Color::White);
    sf::Vector2f btnExit = { cx - btnW.x / 2, H * 0.64f };
    tExit.setPosition({ btnExit.x + 95, btnExit.y + 14 });

    // ---- ВИБІР РЕЖИМУ ----
    sf::Text modeTitle(font, "SELECT MODE", 56);
    modeTitle.setFillColor(neonYellow);
    modeTitle.setPosition({ cx - modeTitle.getLocalBounds().size.x / 2, H * 0.12f });

    sf::Vector2f btnModeW = { 320,58 };

    sf::Text tVsComp(font, "VS COMPUTER", 28); tVsComp.setFillColor(sf::Color::White);
    sf::Vector2f btnVsComp = { cx - btnModeW.x / 2, H * 0.40f };
    tVsComp.setPosition({ btnVsComp.x + 55, btnVsComp.y + 14 });

    sf::Text tVsFriend(font, "VS FRIEND", 28); tVsFriend.setFillColor(sf::Color::White);
    sf::Vector2f btnVsFriend = { cx - btnModeW.x / 2, H * 0.53f };
    tVsFriend.setPosition({ btnVsFriend.x + 75, btnVsFriend.y + 14 });

    sf::Text tBack(font, "BACK", 24); tBack.setFillColor(sf::Color::White);
    sf::Vector2f btnBackPos = { cx - 120, H * 0.66f };
    tBack.setPosition({ btnBackPos.x + 70, btnBackPos.y + 10 });

    // ---- SETTINGS ----
    sf::Text settTitle(font, "SETTINGS", 56);
    settTitle.setFillColor(neonYellow);
    settTitle.setPosition({ cx - settTitle.getLocalBounds().size.x / 2, H * 0.10f });

    float sliderW = 400;
    sf::Vector2f slClickPos = { cx - sliderW / 2, H * 0.38f };
    sf::Vector2f slMusicPos = { cx - sliderW / 2, H * 0.55f };

    sf::Text lblClick(font, "Button Sound", 26);
    lblClick.setFillColor(neonBlue);
    lblClick.setPosition({ cx - sliderW / 2, H * 0.30f });

    sf::Text lblMusic(font, "Background Music", 26);
    lblMusic.setFillColor(neonPurple);
    lblMusic.setPosition({ cx - sliderW / 2, H * 0.47f });

    sf::Text tBackSett(font, "BACK", 24); tBackSett.setFillColor(sf::Color::White);
    sf::Vector2f btnBackSett = { cx - 120, H * 0.72f };
    tBackSett.setPosition({ btnBackSett.x + 70, btnBackSett.y + 10 });

    bool draggingClick = false, draggingMusic = false;

    // ---- ГРА ----
    sf::Text p1Label(font, "PLAYER 1", 22);
    p1Label.setFillColor(neonBlue);
    p1Label.setPosition({ W * 0.08f, 20 });

    sf::Text p1Score(font, "Score: 0", 20);
    p1Score.setFillColor(neonBlue);
    p1Score.setPosition({ W * 0.08f, 48 });

    sf::Text p2Label(font, "PLAYER 2", 22);
    p2Label.setFillColor(neonPink);
    p2Label.setPosition({ W * 0.72f, 20 });

    sf::Text p2Score(font, "Score: 0", 20);
    p2Score.setFillColor(neonPink);