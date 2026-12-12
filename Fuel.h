#ifndef FUEL_H_INCLUDED
#define FUEL_H_INCLUDED

class Fuel {
private:
    static constexpr float MAX_FUEL = 100.0f;
    static constexpr float CONSUMPTION_RATE = 2.0f;

    float currentFuel;

public:
    Fuel();

    void reset();
    void update(double deltaTime);
    void refill(float amount);

    float getFuel() const;
    float getMaxFuel() const;
    bool isEmpty() const;

    void draw()const;
};

#endif