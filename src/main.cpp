#include <SFML/Graphics.hpp>
#include <optional>
#include <cstdio>

class Player {
private:
    sf::Sprite m_sprite;   
    float m_speed;

public:
    Player(sf::Texture& texture, float startX, float startY) 
        : m_speed(5.0f), m_sprite(texture) 
    {
        // 1. 이미지 크기 계산
        sf::Vector2u texSize = texture.getSize();
        int frameW = texSize.x / 8;
        int frameH = texSize.y / 3;

        // 2. [핵심] 미세 조정값 (아까 찾으신 offsetX 값을 여기에 똑같이 넣으세요!)
        int offsetX = 15; 
        int offsetY = 0;

        // 3. 맨 처음 시작할 때 "정면"을 바라보도록 설정 (S키 로직과 동일)
        m_sprite.setTextureRect(sf::IntRect({0 + offsetX, 0 + offsetY}, {frameW, frameH}));

        m_sprite.setOrigin({(float)frameW / 2, (float)frameH / 2});
        
        // 4. 크기와 위치 설정
        m_sprite.setScale({1.0f, 1.0f}); 
        m_sprite.setPosition({startX, startY});
    }

void update() {
    sf::Vector2f pos = m_sprite.getPosition();
    
    // 이미지 크기 다시 계산 (이미 생성자에서 구한 값을 변수로 두면 더 좋지만, 여기서 계산해도 됩니다)
    sf::Vector2u texSize = m_sprite.getTexture().getSize();
    float halfW = (texSize.x / 8.0f) / 2.0f; // 캐릭터 너비의 절반
    float halfH = (texSize.y / 3.0f) / 2.0f; // 캐릭터 높이의 절반

    // 키 입력 로직 (생략 - 이전과 동일)

    // [수정된 화면 밖 탈출 방지]
    // 왼쪽 벽: 중앙 좌표가 halfW보다 작아지지 않게 함
    if (pos.x < halfW) pos.x = halfW;
    
    // 오른쪽 벽: 화면 너비(800)에서 절반만큼 뺀 곳까지만 허용
    if (pos.x > 800 - halfW) pos.x = 800 - halfW;
    
    // 위쪽 벽: 중앙 좌표가 halfH보다 작아지지 않게 함
    if (pos.y < halfH) pos.y = halfH;
    
    // 아래쪽 벽: 화면 높이(600)에서 절반만큼 뺀 곳까지만 허용
    if (pos.y > 600 - halfH) pos.y = 600 - halfH;

    m_sprite.setPosition(pos);
}

    void draw(sf::RenderWindow& window) {
        window.draw(m_sprite);
    }
};

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "My Game");
    window.setFramerateLimit(60);

    // [중요] 텍스처를 main에서 먼저 로드합니다.
    sf::Texture playerTexture;
    if (!playerTexture.loadFromFile("/Users/lute/Desktop/tw/mygame/player.png")) {
        printf("Error: Could not load player.png\n");
        return -1;
    }
    printf("Texture loaded successfully in main!\n");

    // 로드된 텍스처를 플레이어에게 전달합니다.
    Player myPlayer(playerTexture, 400.f, 300.f);

    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        myPlayer.update();

        window.clear(sf::Color::White); // 배경은 흰색
        myPlayer.draw(window); 
        window.display();    
    }

    return 0;
}