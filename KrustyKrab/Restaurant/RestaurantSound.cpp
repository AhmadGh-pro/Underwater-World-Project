#include <windows.h>
#include <mmsystem.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "RestaurantSound.h"
#include "KrustyKrabLayout.h"

#pragma comment(lib, "winmm.lib")

// ---- Volumes, 0 to 1000 (change these to taste) ----
static const float CHATTER_WITH_MUSIC = 250.0f;
static const float CHATTER_NORMAL     = 1000.0f;
static const float CHATTER_SQUIDWARD  = 180.0f;
static const float MUSIC_NORMAL       = 800.0f;
static const float MUSIC_SQUIDWARD    = 200.0f;
static const float FADE_SPEED         = 1500.0f;  // units per second

// Squidward's place, and how close counts as "near".
static const float SQUIDWARD_X = 0.0f;
static const float SQUIDWARD_Z = 1.3f;
static const float NEAR_DISTANCE = 3.8f;
static const float FAR_DISTANCE  = 4.3f;

// ---- The world around the restaurant (world coordinates) ----
static const int WATER_OUTSIDE = 700;
static const int WATER_INSIDE  = 700;
static const int ISLAND_VOLUME = 550;
static const int BUBBLE_VOLUME = 600;
static const int BOAT_VOLUME   = 450;

// The plaza and street region.
static const float REGION_HALF_X = 31.0f;
static const float REGION_MIN_Z  = -11.0f;
static const float REGION_MAX_Z  = 40.0f;
static const float STREET_NEAR_Z = 26.0f;   // the street starts at 30

// A random number of seconds between low and high.
static float Wait(float low, float high)
{
    return low + (high - low) * rand() / RAND_MAX;
}

static void Mci(const char* command)
{
    mciSendStringA(command, NULL, 0, NULL);
}

static void Open(const char* file, const char* name)
{
    char command[200];
    sprintf(command, "open \"sounds\\%s\" type mpegvideo alias %s",
            file, name);
    Mci(command);
}

static void Volume(const char* name, float volume)
{
    char command[80];
    sprintf(command, "setaudio %s volume to %d", name, (int)volume);
    Mci(command);
}

static bool IsStopped(const char* name)
{
    char command[80];
    char answer[32] = "";
    sprintf(command, "status %s mode", name);
    mciSendStringA(command, answer, sizeof(answer), NULL);
    return strcmp(answer, "playing") != 0;
}

// Moves a value towards its target without jumping.
static float Approach(float value, float target, float step)
{
    if (value < target)
        return value + step < target ? value + step : target;
    return value - step > target ? value - step : target;
}

RestaurantSound::RestaurantSound()
    : zone(OUTSIDE), musicOn(false), nearSquidward(false),
      chatterVolume(-1.0f), musicVolume(-1.0f),
      inRegion(false), bubbleTimer(3.0f), boatTimer(1.0f),
      waterVolume(-1.0f)
{
}

RestaurantSound::~RestaurantSound()
{
    Mci("close all");
}

void RestaurantSound::Initialize()
{
    Open("hallOst.mp3", "music");
    Open("hall.mp3", "chatter");
    Open("krabs.mp3", "krabs");
    Open("spongebob.mp3", "spongebob");
    Open("squidward.mp3", "squidward");

    Open("world.mp3", "water");
    Open("island.mp3", "island");
    Open("bubbles.mp3", "bubbles");
    Open("boat.mp3", "boat");

    Volume("island", ISLAND_VOLUME);
    Volume("bubbles", BUBBLE_VOLUME);
    Volume("boat", BOAT_VOLUME);
    Mci("play water repeat");
}

RestaurantSound::Zone RestaurantSound::FindZone(float x, float y,
                                                float z) const
{
    using namespace KrustyKrabLayout;

    const float wallZ =
        (ROOM_PARTITION_BACK_Z + ROOM_PARTITION_FRONT_Z) * 0.5f;

    // Above the roof, beside or beyond the building.
    if (y > 5.6f || x < ROOM_LEFT_X || x > ROOM_RIGHT_X ||
        z < BACK_WALL_OUTER_Z || z > FRONT_GLASS_Z)
        return OUTSIDE;

    if (z > wallZ)
        return HALL;
    if (x < OFFICE_KITCHEN_WALL_CENTER_X)
        return OFFICE;
    if (x < KITCHEN_RESTROOM_WALL_CENTER_X)
        return KITCHEN;
    return RESTROOM;
}

void RestaurantSound::EnterZone(Zone next, float x, float z)
{
    // Leaving the old place.
    if (zone == HALL)
    {
        Mci("pause chatter");
        Mci("pause music");
    }
    if (zone == OFFICE)
        Mci("stop krabs");
    if (zone == KITCHEN)
        Mci("stop spongebob");

    if (next == OUTSIDE)
    {
        Mci("stop music");
        musicOn = false;
    }

    if (next != OUTSIDE)
        Mci("stop island");

    if (next == HALL)
    {
        // The music starts only when coming in by the main door.
        const bool mainDoor = zone == OUTSIDE &&
            fabsf(x) < KrustyKrabLayout::FRONT_DOOR_HALF_WIDTH + 0.3f &&
            z > KrustyKrabLayout::FRONT_GLASS_Z - 1.0f;

        chatterVolume = -1.0f;   // set both volumes again
        musicVolume = -1.0f;

        if (mainDoor)
        {
            musicOn = true;
            Mci("play music from 0");
        }
        else if (musicOn)
        {
            Mci("play music");   // continue where it paused
        }

        Mci("play chatter repeat");
    }

    if (next == OFFICE)
        Mci("play krabs from 0");
    if (next == KITCHEN)
        Mci("play spongebob from 0");

    zone = next;
}

void RestaurantSound::SetChatterVolume(float volume)
{
    if ((int)volume != (int)chatterVolume)
        Volume("chatter", volume);
    chatterVolume = volume;
}

void RestaurantSound::SetMusicVolume(float volume)
{
    if ((int)volume != (int)musicVolume)
        Volume("music", volume);
    musicVolume = volume;
}

void RestaurantSound::UpdateWorld(float x, float y, float z,
                                  float deltaTime)
{
    // Back to world coordinates.
    const float worldX = x + KrustyKrabLayout::WORLD_CENTER_X;
    const float worldZ = z + KrustyKrabLayout::WORLD_CENTER_Z;
    const bool outside = zone == OUTSIDE;

    // Water is always there, softer inside the building.
    const float water = (float)(outside ? WATER_OUTSIDE : WATER_INSIDE);
    if (water != waterVolume)
    {
        waterVolume = water;
        Volume("water", waterVolume);
    }

    // Check once a second that the water is still playing.
    static float waterCheck = 0.0f;
    waterCheck -= deltaTime;
    if (waterCheck <= 0.0f)
    {
        waterCheck = 1.0f;
        if (IsStopped("water"))
            Mci("play water from 0 repeat");
    }

    bubbleTimer -= deltaTime;
    if (bubbleTimer <= 0.0f)
    {
        Mci("play bubbles from 0");
        bubbleTimer = Wait(7.0f, 15.0f);
    }

    // A small margin stops the music restarting on the border.
    const float margin = inRegion ? 2.0f : 0.0f;
    const bool nowInRegion =
        fabsf(worldX) < REGION_HALF_X + margin &&
        worldZ > REGION_MIN_Z - margin &&
        worldZ < REGION_MAX_Z + margin;

    // Plays once on each arrival from another region.
    if (nowInRegion != inRegion)
    {
        inRegion = nowInRegion;
        Mci(inRegion && outside ? "play island from 0" : "stop island");
    }
    if (outside && inRegion && worldZ > STREET_NEAR_Z && y < 8.0f)
    {
        boatTimer -= deltaTime;
        if (boatTimer <= 0.0f)
        {
            Mci("play boat from 0");
            boatTimer = Wait(6.0f, 13.0f);
        }
    }
}

void RestaurantSound::Update(float x, float y, float z, float deltaTime)
{
    const Zone next = FindZone(x, y, z);
    if (next != zone)
        EnterZone(next, x, z);

    UpdateWorld(x, y, z, deltaTime);

    // ---- Squidward ----
    const float dx = x - SQUIDWARD_X;
    const float dz = z - SQUIDWARD_Z;
    const float distance = sqrtf(dx * dx + dz * dz);
    const float limit = nearSquidward ? FAR_DISTANCE : NEAR_DISTANCE;
    const bool nowNear = zone == HALL && distance < limit;

    if (nowNear != nearSquidward)
    {
        nearSquidward = nowNear;
        Mci(nowNear ? "play squidward from 0" : "stop squidward");
    }

    if (zone != HALL)
        return;

    if (musicOn && IsStopped("music"))
        musicOn = false;

    // ---- Volumes ----
    float chatter = musicOn ? CHATTER_WITH_MUSIC : CHATTER_NORMAL;
    float music = MUSIC_NORMAL;
    if (nearSquidward)
    {
        chatter = CHATTER_SQUIDWARD;
        music = MUSIC_SQUIDWARD;
    }

    const float step = FADE_SPEED * deltaTime;
    SetChatterVolume(chatterVolume < 0.0f
        ? chatter : Approach(chatterVolume, chatter, step));
    SetMusicVolume(musicVolume < 0.0f
        ? music : Approach(musicVolume, music, step));
}
