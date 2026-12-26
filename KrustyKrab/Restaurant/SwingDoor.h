#pragma once

// =====================================================
// The opening angle of a door: 0 = closed, 90 = open.
// Toggle() changes the goal, Update() moves toward it.
// =====================================================
class SwingDoor
{
public:
    SwingDoor() : angle(0.0f), target(0.0f) {}

    void Toggle()
    {
        target = (target > 0.0f) ? 0.0f : 90.0f;
    }

    void Update(float deltaTime)
    {
        const float SPEED = 110.0f;            // degrees per second
        const float step = SPEED * deltaTime;

        if (angle < target)
            angle = (angle + step < target) ? angle + step : target;
        else if (angle > target)
            angle = (angle - step > target) ? angle - step : target;
    }

    float Angle() const { return angle; }

private:
    float angle;
    float target;
};
