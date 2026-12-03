#include "global.h"
#include "string_util.h"
#include "move_relearner.h"
#include "test/test.h"

void MoveNurse_BufferEggMovePrice(void);
void MoveNurse_BufferTutorMovePrice(void);

TEST("Move Nurse prices: Egg move 100, Tutor move 200")
{
    EXPECT_EQ(MOVE_NURSE_EGG_MOVE_PRICE, 100);
    EXPECT_EQ(MOVE_NURSE_TUTOR_MOVE_PRICE, 200);
}

TEST("Move Nurse price specials buffer the price shown in her text")
{
    MoveNurse_BufferEggMovePrice();
    EXPECT_EQ(StringCompare(gStringVar1, COMPOUND_STRING("100")), 0);
    MoveNurse_BufferTutorMovePrice();
    EXPECT_EQ(StringCompare(gStringVar1, COMPOUND_STRING("200")), 0);
}
