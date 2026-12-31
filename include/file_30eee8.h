/* Everything in the game moves by one frame, and the times that takes. */
#ifndef FILE_30EEE8_H
#define FILE_30EEE8_H

/* how long the parts of Move took, with the sign changed. GUESS: the names */
extern int ObjTime;
extern int CollisionTime;
extern int MoveTime;

void Move();
void MoveObj();
void MoveEffect();

#endif
