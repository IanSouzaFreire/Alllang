// C++

struct Vec2 {
  double x, y;

  explicit constexpr Vec2(double X, double Y) noexcept
  : x(X), y(Y) {}

  constexpr inline Vec2& operator=(const Vec2& other) noexcept = default;

  constexpr inline Vec2 operator+(const Vec2& other) noexcept {
    return Vec2{ this->x + other.x, this->y + other.y };
  }

  constexpr inline Vec2 scale(double scalar) noexcept {
    return Vec2{ this->x * scalar, this->y * scalar };
  }
};

struct Size {
  double width, height;

  explicit constexpr Size(double w, double h) noexcept
  : width(w), height(h) {}
};

class MovableObject;

class GameObject {
  friend MovableObject;
  Vec2 position;
  Size size;
public:

  constexpr GameObject(const Vec2& position_, const Size& size_) noexcept
  : position(position_), size(size_) {}

  constexpr inline bool horizontalCollision(const GameObject& other) noexcept {
    return (other.position.x < this->position.x + this->size.width &&
            other.position.x + other.size.width > this->position.x);
  }

  constexpr inline bool verticalCollision(const GameObject& other) noexcept {
    return (other.position.y < this->position.y + this->size.height &&
            other.position.y + other.size.height > this->position.y);
  }

  bool collide(const GameObject& other) noexcept {
    return this->horizontalCollision(other) && this->verticalCollision(other);
  }
};

class Car;

class MovableObject : GameObject {
  friend Car;
  Vec2 velocity;
  Vec2 acceleration;
public:
  constexpr MovableObject(const Vec2& position, const Size& size, const Vec2& velocity, const Vec2& acceleration) noexcept
  : GameObject::GameObject(position, size), velocity(velocity), acceleration(acceleration) {}

  constexpr inline void update(double deltaTime) noexcept {
    this->velocity = this->velocity + this->acceleration.scale(deltaTime);
    this->position = this->position + this->velocity.scale(deltaTime);
  }
};

class Car : MovableObject {
  double turnAngle;
public:
  Car(const Vec2& position, const Size& size, const Vec2& velocity, const Vec2& acceleration, const double& turnAngle) noexcept
  : MovableObject::MovableObject(position, size, velocity, acceleration), turnAngle(turnAngle) {}

  void turn(const double& angle) noexcept {
    this->turnAngle += angle;
  }

  void update(const double& deltaTime) noexcept {
    MovableObject::update(deltaTime);
  }
};
