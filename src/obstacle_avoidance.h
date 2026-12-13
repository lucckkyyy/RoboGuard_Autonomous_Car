#ifndef OBSTACLE_AVOIDANCE_H
#define OBSTACLE_AVOIDANCE_H

#include <stdbool.h>

/*
 * Returns true when an obstacle is closer than 12.0 cm.
 * Returns false at exactly 12.0 cm or farther away.
 */
bool obstacle_detected(float distance_cm);

#endif
