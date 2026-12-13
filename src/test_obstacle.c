/*
 * RoboGuard - test_obstacle.c
 * Unit tests for obstacle_detected().
 *
 * Compile:
 *   gcc -std=c11 -Wall -Wextra -pedantic obstacle_avoidance.c test_obstacle.c -o test_obstacle
 *
 * Run:
 *   ./test_obstacle
 */

#include <assert.h>
#include <stdio.h>
#include "obstacle_avoidance.h"

int main(void)
{
    /* Below the 12 cm threshold: obstacle must be detected. */
    assert(obstacle_detected(11.0f) == true);

    /* Exactly at 12 cm: must NOT be classified as an obstacle. */
    assert(obstacle_detected(12.0f) == false);

    /* Above the threshold: no obstacle. */
    assert(obstacle_detected(13.0f) == false);

    printf("Obstacle Detection Test PASSED\n");
    return 0;
}
