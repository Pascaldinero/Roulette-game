#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <algorithm>

int main() {
    srand(static_cast<unsigned>(time(0)));

    sf::RenderWindow window(sf::VideoMode({900, 650}), "Roulette Game");

    sf::Font font;
    if (!font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) {
        return 1;
    }

    std::vector<int> redNumbers = {
        1,3,5,7,9,12,14,16,18,
        19,21,23,25,27,30,32,34,36
    };

    int balance = 100;
    int betAmount = 10;
    std::string selectedBet = "Red";
    int selectedNumber = -1;

    sf::Text title(font, "Roulette Game", 36);
    title.setPosition({300, 10});

    sf::Text info(font, "", 20);
    info.setPosition({200, 60});

    sf::Text resultText(font, "Choose a bet, then press SPIN", 22);
    resultText.setPosition({250, 95});

    sf::RectangleShape redButton({120, 40});
    redButton.setPosition({40, 150});
    redButton.setFillColor(sf::Color::Red);

    sf::RectangleShape blackButton({120, 40});
    blackButton.setPosition({180, 150});
    blackButton.setFillColor(sf::Color::Black);

    sf::RectangleShape evenButton({120, 40});
    evenButton.setPosition({320, 150});
    evenButton.setFillColor(sf::Color(170,170,170));

    sf::RectangleShape oddButton({120, 40});
    oddButton.setPosition({460, 150});
    oddButton.setFillColor(sf::Color(170,170,170));

    sf::RectangleShape clearButton({150, 40});
    clearButton.setPosition({600, 150});
    clearButton.setFillColor(sf::Color(255,140,0));

    sf::Text redText(font, "RED", 18);
    redText.setPosition({75, 160});

    sf::Text blackText(font, "BLACK", 18);
    blackText.setPosition({210, 160});

    sf::Text evenText(font, "EVEN", 18);
    evenText.setPosition({355, 160});

    sf::Text oddText(font, "ODD", 18);
    oddText.setPosition({500, 160});

    sf::Text clearText(font, "CLEAR NUMS", 16);
    clearText.setPosition({615, 160});

    sf::RectangleShape spinButton({200, 55});
    spinButton.setPosition({350, 550});
    spinButton.setFillColor(sf::Color::Green);

    sf::Text spinText(font, "SPIN", 26);
    spinText.setPosition({420, 560});

    std::vector<sf::RectangleShape> boxes;
    std::vector<sf::Text> texts;

    int num = 0;
    int startX = 120;
    int startY = 230;

    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 10 && num <= 36; col++) {
            sf::RectangleShape box({60, 40});
            box.setPosition({(float)(startX + col * 70), (float)(startY + row * 50)});

            bool isRed = std::find(redNumbers.begin(), redNumbers.end(), num) != redNumbers.end();

            if (num == 0)
                box.setFillColor(sf::Color::Green);
            else if (isRed)
                box.setFillColor(sf::Color::Red);
            else
                box.setFillColor(sf::Color::Black);

            sf::Text t(font, std::to_string(num), 18);
            t.setPosition({box.getPosition().x + 20, box.getPosition().y + 8});

            boxes.push_back(box);
            texts.push_back(t);

            num++;
        }
    }

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                sf::Vector2f click((float)mouse->position.x, (float)mouse->position.y);

                if (redButton.getGlobalBounds().contains(click)) {
                    selectedBet = "Red";
                    selectedNumber = -1;
                }

                if (blackButton.getGlobalBounds().contains(click)) {
                    selectedBet = "Black";
                    selectedNumber = -1;
                }

                if (evenButton.getGlobalBounds().contains(click)) {
                    selectedBet = "Even";
                    selectedNumber = -1;
                }

                if (oddButton.getGlobalBounds().contains(click)) {
                    selectedBet = "Odd";
                    selectedNumber = -1;
                }

                if (clearButton.getGlobalBounds().contains(click)) {
                    selectedBet = "None";
                    selectedNumber = -1;
                }

                for (int i = 0; i < (int)boxes.size(); i++) {
                    if (boxes[i].getGlobalBounds().contains(click)) {
                        selectedBet = "Number";
                        selectedNumber = i;
                    }
                }

                if (spinButton.getGlobalBounds().contains(click)) {
                    int result = rand() % 37;
                    bool isRed = std::find(redNumbers.begin(), redNumbers.end(), result) != redNumbers.end();
                    std::string color = (result == 0) ? "Green" : (isRed ? "Red" : "Black");

                    bool win = false;

                    if (selectedBet == "Red" && color == "Red") win = true;
                    if (selectedBet == "Black" && color == "Black") win = true;
                    if (selectedBet == "Even" && result != 0 && result % 2 == 0) win = true;
                    if (selectedBet == "Odd" && result % 2 == 1) win = true;
                    if (selectedBet == "Number" && selectedNumber == result) win = true;

                    if (win) {
                        balance += betAmount;
                        resultText.setString("Result: " + std::to_string(result) + " " + color + " | You won!");
                    } else {
                        balance -= betAmount;
                        resultText.setString("Result: " + std::to_string(result) + " " + color + " | You lost.");
                    }
                }
            }
        }

        info.setString("Balance: $" + std::to_string(balance) +
                       " | Bet: $10 | Selected: " + selectedBet +
                       (selectedNumber >= 0 ? " " + std::to_string(selectedNumber) : ""));

        window.clear(sf::Color(0, 130, 0));

        window.draw(title);
        window.draw(info);
        window.draw(resultText);

        window.draw(redButton);
        window.draw(blackButton);
        window.draw(evenButton);
        window.draw(oddButton);
        window.draw(clearButton);

        window.draw(redText);
        window.draw(blackText);
        window.draw(evenText);
        window.draw(oddText);
        window.draw(clearText);

        for (int i = 0; i < (int)boxes.size(); i++) {
            window.draw(boxes[i]);
            window.draw(texts[i]);
        }

        window.draw(spinButton);
        window.draw(spinText);

        window.display();
    }

    return 0;
}