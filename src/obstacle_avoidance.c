/*
 * RoboGuard - obstacle_avoidance.c
 * EET 3350 Embedded Systems Testing Assignment
 *
 * Project: RoboGuard - Smart Obstacle-Avoiding Robot Car
 * Team: Aryan Rajguru, Anjaelo Johnson, Sujal Aher
 *
 * This module contains the obstacle decision function tested in the
 * team's reference PDF. The HC-SR04 measurement is passed in centimeters.
 */

#include "obstacle_avoidance.h"

bool obstacle_detected(float distance_cm)
{
    /*
     * Use a strict less-than comparison.
     * 11 cm -> true  (obstacle)
     * 12 cm -> false (threshold itself is not an obstacle)
     * 13 cm -> false (clear)
     */
    if (distance_cm < 12.0f)
    {
        return true;
    }

    return false;
}
