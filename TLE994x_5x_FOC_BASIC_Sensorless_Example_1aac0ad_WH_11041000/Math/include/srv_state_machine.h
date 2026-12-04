/*********************************************************************************************************************
 *
 * Copyright (c) Infineon Technologies AG
 * All rights reserved.
 *
 ********************************************************************************************************************/

#ifndef SRV_STATE_MACHINE_H
#define SRV_STATE_MACHINE_H

/*********************************************************************************************************************
 * Includes
 ********************************************************************************************************************/
#include "stdint.h"

/*********************************************************************************************************************
 * Defines, Typedefs, Enums
 ********************************************************************************************************************/

/**
 * \brief General function pointer for state machine functions entry, do, transition, exit.
 */
typedef void (*t_stm_func_pointer)(void *self);

/**
 * \brief General state machine structure.
 */
typedef struct
{
    uint16_t                  pri_last_state;
    uint16_t                  par_actual_state;
    uint16_t                  pub_new_state;
    const t_stm_func_pointer *pri_state_entry;
    const t_stm_func_pointer *pri_state_do;
    const t_stm_func_pointer *pri_state_transition;
    const t_stm_func_pointer *pri_state_exit;
} t_stm_structure;

/*********************************************************************************************************************
 * Data declaration (extern, extern const)
 ********************************************************************************************************************/

/*********************************************************************************************************************
 * Static inline function prototypes
 ********************************************************************************************************************/

/**
 * \brief Get the actual state of the state machine.
 *
 * \param[inout] stm Reference to state machine
 *
 * \return actual state as numeral
 */
static inline uint16_t f_stm_get_actual_state(const t_stm_structure *stm);

/**
 * \brief Set the actual state of the state machine.
 *
 * \param[in] stm Reference to state machine
 * \param[in] state actual state as numeral
 */
static inline void f_stm_set_actual_state(t_stm_structure *stm, uint16_t state);

/**
 * \brief Set the new state of the state machine.
 *
 * \param[in] stm Reference to state machine
 * \param[in] state new state as numeral
 */
static inline void f_stm_set_new_state(t_stm_structure *stm, uint16_t state);

/*********************************************************************************************************************
 * Public function prototypes
 ********************************************************************************************************************/

/**
 * \brief Execute state machine.
 *
 * \param[in] stm Reference to state machine
 */
extern void f_stm_execute(t_stm_structure *stm, void *self);

/**
 * \brief Default state handler which can be used in case a state handler (e.g. entry, do, transition, exit) shall not
 * be used.
 */
extern void f_stm_default_state_handler(void *self);

/*********************************************************************************************************************
 * Static inline function bodies
 ********************************************************************************************************************/
static inline uint16_t f_stm_get_actual_state(const t_stm_structure *stm)
{
    return stm->par_actual_state;
}


static inline void f_stm_set_actual_state(t_stm_structure *stm, uint16_t state)
{
    stm->par_actual_state = state;
}


/* polyspace-begin GUIDELINE:SC04 [Justified:Low] "This function shall serve as a library function for other modules and
 * ensure the same behavior for all of them." */
static inline void f_stm_set_new_state(t_stm_structure *stm, uint16_t state)
{
    stm->pub_new_state = state;
}


/* polyspace-end GUIDELINE:SC04 [Justified:Low] */

#endif /* SRV_STATE_MACHINE_H */
