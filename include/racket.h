class Racket {
public:
  explicit Racket(int initialY = 0, int initialX = 0, int fieldHeight = 20);

  void drawRacket() const;
  void moveUp();
  void moveDown();
  int positionX() const;
  int positionY() const;
  void updatePos();

private:
  int maximumY = 0;
  int y = 0;
  int x = 0;
};