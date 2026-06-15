#include "buffer/clock_replacer.h"

#include "gtest/gtest.h"

TEST(CLOCKReplacerTest, BasicTest) {
  CLOCKReplacer clock_replacer(7);

  // Unpin six elements (added with reference bit 1).
  clock_replacer.Unpin(1);
  clock_replacer.Unpin(2);
  clock_replacer.Unpin(3);
  clock_replacer.Unpin(4);
  clock_replacer.Unpin(5);
  clock_replacer.Unpin(6);
  clock_replacer.Unpin(1);  // duplicate, ignored
  EXPECT_EQ(6, clock_replacer.Size());

  // First sweep clears all ref bits; second sweep evicts FIFO order.
  // Frames were inserted 1,2,3,4,5,6. After one full sweep, all bits are 0
  // and the list order is unchanged, so eviction order is 1,2,3,4,5,6.
  int v;
  EXPECT_TRUE(clock_replacer.Victim(&v));
  EXPECT_EQ(1, v);
  EXPECT_TRUE(clock_replacer.Victim(&v));
  EXPECT_EQ(2, v);
  EXPECT_TRUE(clock_replacer.Victim(&v));
  EXPECT_EQ(3, v);

  // Pin frames already victimized => no effect.
  clock_replacer.Pin(3);
  clock_replacer.Pin(4);
  EXPECT_EQ(2, clock_replacer.Size());

  // Unpin 4: it is reinserted at tail with ref bit 1.
  clock_replacer.Unpin(4);

  // Remaining list: 5(ref=0), 6(ref=0), 4(ref=1). Victim sweeps:
  // 5 has bit 0 -> evict.
  EXPECT_TRUE(clock_replacer.Victim(&v));
  EXPECT_EQ(5, v);
  // 6 has bit 0 -> evict.
  EXPECT_TRUE(clock_replacer.Victim(&v));
  EXPECT_EQ(6, v);
  // 4 has bit 1 -> cleared and rotated. Now only 4 with bit 0 -> evict.
  EXPECT_TRUE(clock_replacer.Victim(&v));
  EXPECT_EQ(4, v);

  EXPECT_EQ(0, clock_replacer.Size());
  EXPECT_FALSE(clock_replacer.Victim(&v));
}
