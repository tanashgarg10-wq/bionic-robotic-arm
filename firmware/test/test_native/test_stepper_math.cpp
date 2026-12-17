#include "StepperJoint.h"
#include <unity.h>
void test_math() {
  StepperJoint base(cfg::axes[0]), elbow(cfg::axes[1]);
  TEST_ASSERT_EQUAL_INT(-800, base.steps(-45));
  TEST_ASSERT_EQUAL_INT(12000, elbow.steps(90));
  TEST_ASSERT_FLOAT_WITHIN(.04, 32.1, base.toDegrees(base.steps(32.1)));
  TEST_ASSERT_FLOAT_WITHIN(.01, 75.2, elbow.toDegrees(elbow.steps(75.2)));
  TEST_ASSERT_FALSE(elbow.accepts(-1));
  TEST_ASSERT_FALSE(base.accepts(171));
  TEST_ASSERT_TRUE(base.accepts(-170));
  TEST_ASSERT_TRUE(elbow.accepts(135));
}
