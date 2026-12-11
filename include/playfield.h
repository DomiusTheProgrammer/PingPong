class Playfield {
public:
  Playfield(int width = 20, int height = 20)
      : width_(width), height_(height), x_(0), y_(0) {}
  void draw();
  void update();
  void reset();

  int innerHeight() const;
  int width() const;
  int height() const;

private:
  int width_;
  int height_;
  int x_;
  int y_;
};