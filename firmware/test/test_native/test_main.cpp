#include <unity.h>
void setUp() {}
void tearDown() {}
void test_parser(), test_mapping(), test_math(), test_poses(), test_inputs(),
    test_latches();
int main() {
  UNITY_BEGIN();
  RUN_TEST(test_parser);
  RUN_TEST(test_mapping);
  RUN_TEST(test_math);
  RUN_TEST(test_poses);
  RUN_TEST(test_inputs);
  RUN_TEST(test_latches);
  return UNITY_END();
}
