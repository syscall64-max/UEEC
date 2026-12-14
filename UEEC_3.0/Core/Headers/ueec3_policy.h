#ifndef UEEC3_POLICY_H
#define UEEC3_POLICY_H

/* Abstract policy model only: no allocation, mapping or execution.
 * Feasibility is supplied by the caller as a simulated outcome.
 */
typedef enum {
    UEEC3_AUTO=0, UEEC3_MONOLITHIC, UEEC3_HYBRID, UEEC3_SCATTERED,
    UEEC3_NO_STRATEGY
} ueec3_strategy;

static inline ueec3_strategy ueec3_choose_strategy(
    ueec3_strategy requested, unsigned valid, unsigned feasible)
{
    if (valid!=1 || (feasible & ~7u))
        return UEEC3_NO_STRATEGY;
    if (requested==UEEC3_AUTO) {
        if (feasible&1u) return UEEC3_MONOLITHIC;
        if (feasible&2u) return UEEC3_HYBRID;
        if (feasible&4u) return UEEC3_SCATTERED;
        return UEEC3_NO_STRATEGY;
    }
    if (requested==UEEC3_MONOLITHIC) return feasible&1u?requested:UEEC3_NO_STRATEGY;
    if (requested==UEEC3_HYBRID) return feasible&2u?requested:UEEC3_NO_STRATEGY;
    if (requested==UEEC3_SCATTERED) return feasible&4u?requested:UEEC3_NO_STRATEGY;
    return UEEC3_NO_STRATEGY;
}
#endif
