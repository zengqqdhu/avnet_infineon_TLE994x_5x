/*********************************************************************************************************************
 *
 * Copyright (c) Infineon Technologies AG
 * All rights reserved.
 *
 ********************************************************************************************************************/

/*********************************************************************************************************************
 * Includes
 ********************************************************************************************************************/
#include "srv_state_machine.h"

/*********************************************************************************************************************
 * Defines, Typedefs, Enums
 ********************************************************************************************************************/

/*********************************************************************************************************************
 * Data declaration (non-static, static, static const)
 ********************************************************************************************************************/

/*********************************************************************************************************************
 * Private function prototypes
 ********************************************************************************************************************/

/*********************************************************************************************************************
 * Public function bodies
 ********************************************************************************************************************/

/* polyspace-begin GUIDELINE:SC18 [Justified:Low] "This function shall remain unchanged as it displays a general
 * sequence of a state machine." */
void f_stm_execute(t_stm_structure *stm, void *self)
{
    /* Call entry handler of actual state if it was changed. */
    if (stm->par_actual_state != stm->pri_last_state)
    {
        stm->pri_state_entry[stm->par_actual_state](self);

        /* Update last state to execute entry handler only once. */
        stm->pri_last_state = stm->par_actual_state;
    }

    /* Call state do handler. */
    stm->pri_state_do[stm->par_actual_state](self);

    /* Call check for state transition handler. */
    stm->pri_state_transition[stm->par_actual_state](self);

    /* Call state exit handler if new state was updated. */
    if (stm->par_actual_state != stm->pub_new_state)
    {
        stm->pri_state_exit[stm->par_actual_state](self);

        /* Update actual state to execute state exit handler only once. */
        stm->par_actual_state = stm->pub_new_state;
    }
}


/* polyspace-end GUIDELINE:SC18 [Justified:Low] */
void f_stm_default_state_handler(void *self)
{
    /* Default state handler */
    (void)self;
}


/*********************************************************************************************************************
 * Private function bodies
 ********************************************************************************************************************/
