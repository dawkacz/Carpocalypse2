#ifndef CARPOCALYPSE2_STEADY_ORDER_H
#define CARPOCALYPSE2_STEADY_ORDER_H

/* BRender sorts the faces of a model by the address of their material, and that order decides in which order the game
 * finds the faces that a car hits. Today's systems give memory another address in each run. With pOn not 0, models that
 * are prepared from now on have their faces in the order of their materials' names, and of materials with the same name
 * the one that comes first in the model, which is the same in every run. */
void SteadyOrder_Switch(int pOn);

#endif
