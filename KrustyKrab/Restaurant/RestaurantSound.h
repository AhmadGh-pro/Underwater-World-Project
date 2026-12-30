#pragma once

// =====================================================
// Restaurant sounds (Windows MCI, files in "sounds"):
//   main door -> music with quiet chatter, then chatter
//   hall      -> chatter
//   office    -> Mr. Krabs
//   kitchen   -> SpongeBob
//   near Squidward -> chatter gets quieter, he speaks
//   everywhere -> water, and bubbles now and then
//   entering the plaza region -> island music
//   near the street -> boat horn now and then
// =====================================================
class RestaurantSound
{
public:
    RestaurantSound();
    ~RestaurantSound();

    void Initialize();

    // Camera position in restaurant coordinates.
    void Update(float x, float y, float z, float deltaTime);

private:
    enum Zone { OUTSIDE, HALL, OFFICE, KITCHEN, RESTROOM };

    Zone FindZone(float x, float y, float z) const;
    void EnterZone(Zone next, float x, float z);
    void UpdateWorld(float x, float y, float z, float deltaTime);
    void SetChatterVolume(float volume);
    void SetMusicVolume(float volume);

    Zone zone;
    bool musicOn;          // the entrance music has not finished
    bool nearSquidward;
    float chatterVolume;   // 0 to 1000
    float musicVolume;

    bool inRegion;         // inside the plaza and street area
    float bubbleTimer;     // seconds until the next bubbles
    float boatTimer;       // seconds until the next boat sound
    float waterVolume;
};
