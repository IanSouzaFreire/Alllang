// JAI

struct Vec2 {
  float64 x;
  float64 y;

  Vec2::Vec2(float64 _x, float64 _y) {
    x = _x; y = _y;
  }

  Vec2::add(Vec2 other) {
    x += other.x; y += other.y;
  }

  Vec2::scale(float64 scalar) {
    x *= scalar; y *= scalar;
  }
};

struct Size {
  float64 width;
  float64 height;

  Size::Size(float64 w, float64 h) {
    width = w; height = h;
  }
};

struct GameObject {
  Vec2 position;
  Size size;

  GameObject::GameObject(Vec2 p, Size s) {
    position = p; size = s;
  }

  GameObject::horizontalCollision(const GameObject other) {
    return other.position.x < self.position.x + self.size.width &&
           other.position.x + other.size.width > self.position.x;
  }

  GameObject::verticalCollision(const GameObject other) {
    return other.position.y < self.position.y + self.size.height &&
           other.position.y + other.size.height > self.position.y;
  }

  GameObject::collide(const GameObject other) {
    return self.horizontalCollision(other) && self.verticalCollision(other);
  }
};

struct MovableObject {
  GameObject base;
  Vec2 velocity;
  Vec2 acceleration;

  MovableObject::MovableObject(Vec2 position, Size size, Vec2 velocity, Vec2 acceleration) {
    base = GameObject(position, size);
    velocity = velocity;
    acceleration = acceleration;
  }

  MovableObject::update(float64 deltaTime) {
    Vec2 scaledAcc = self.acceleration;
    scaledAcc.scale(deltaTime);
    self.velocity.add(scaledAcc);

    Vec2 scaledVel = self.velocity;
    scaledVel.scale(deltaTime);
    self.base.position.add(scaledVel);
  }
};

struct Car {
  MovableObject base;
  float64 turnAngle;

  Car::Car(Vec2 position, Size size, Vec2 velocity, Vec2 acceleration, float64 turnAngle) {
    base = MovableObject(position, size, velocity, acceleration);
    turnAngle = turnAngle;
  }

  Car::turn(float64 angle) {
    self.turnAngle += angle;
  }

  Car::update(float64 deltaTime) {
    self.base.update(deltaTime);
  }
};
