#include <gtest/gtest.h>

#include <algorithm>
#include <random>
#include <set>
#include <vector>

#include "redBlackTree.cc"

// 辅助函数：验证红黑树的性质
template <typename T>
class RBTreeValidator {
 private:
  using RB_Node = typename RedBlackTree<T>::RB_Node;

  // 获取节点的黑高度，同时验证性质4（红节点的子节点必须是黑色）
  static int getBlackHeight(RB_Node* node, bool& valid) {
    if (!node) return 1;  // 空节点算黑色

    // 性质4：如果节点是红色，其子节点必须是黑色
    if (node->RBc_ == RB_COLOR_RED) {
      if ((node->leftChild_ && node->leftChild_->RBc_ == RB_COLOR_RED) ||
          (node->rightChild_ && node->rightChild_->RBc_ == RB_COLOR_RED)) {
        valid = false;
        return 0;
      }
    }

    int leftHeight = getBlackHeight(node->leftChild_, valid);
    int rightHeight = getBlackHeight(node->rightChild_, valid);

    // 性质5：从任一节点到其叶子节点的所有路径包含相同数目的黑色节点
    if (leftHeight != rightHeight) {
      valid = false;
      return 0;
    }

    return leftHeight + (node->RBc_ == RB_COLOR_BLACK ? 1 : 0);
  }

  // 验证BST性质
  static bool isBST(RB_Node* node, const T* min, const T* max) {
    if (!node) return true;

    if ((min && node->value_ <= *min) || (max && node->value_ >= *max)) {
      return false;
    }

    return isBST(node->leftChild_, min, &node->value_) &&
           isBST(node->rightChild_, &node->value_, max);
  }

  // 验证父指针
  static bool checkParentPointers(RB_Node* node, RB_Node* parent) {
    if (!node) return true;

    if (node->father_ != parent) return false;

    return checkParentPointers(node->leftChild_, node) &&
           checkParentPointers(node->rightChild_, node);
  }

 public:
  // 通过反射访问私有成员（仅用于测试）
  static RB_Node* getRoot(RedBlackTree<T>& tree) {
    // 这里需要通过友元或其他方式访问root_
    // 为简化，假设我们可以通过某种方式访问
    // 实际使用时可能需要添加测试友元类
    return nullptr;  // 需要实现访问方法
  }

  static bool validate(RedBlackTree<T>& tree) {
    RB_Node* root = getRoot(tree);

    // 性质1：节点是红色或黑色（类型保证）
    // 性质2：根是黑色
    if (root && root->RBc_ != RB_COLOR_BLACK) {
      return false;
    }

    // 性质3：所有叶子（NIL）是黑色（隐含）

    // 性质4和5：通过getBlackHeight验证
    bool valid = true;
    getBlackHeight(root, valid);
    if (!valid) return false;

    // 验证BST性质
    if (!isBST(root, nullptr, nullptr)) {
      return false;
    }

    // 验证父指针
    if (!checkParentPointers(root, nullptr)) {
      return false;
    }

    return true;
  }
};

// 基础功能测试
class RedBlackTreeTest : public ::testing::Test {
 protected:
  RedBlackTree<int> tree;
};

// 测试空树
TEST_F(RedBlackTreeTest, EmptyTree) {
  EXPECT_TRUE(tree.empty());
  EXPECT_EQ(tree.size(), 0);
  EXPECT_EQ(tree.begin(), tree.end());
}

// 测试单个元素插入
TEST_F(RedBlackTreeTest, SingleInsert) {
  auto it = tree.insert(10);
  EXPECT_FALSE(tree.empty());
  EXPECT_EQ(tree.size(), 1);
  EXPECT_EQ(*it, 10);

  auto search_it = tree.search(10);
  EXPECT_NE(search_it, tree.end());
  EXPECT_EQ(*search_it, 10);
}

// 测试多个元素插入
TEST_F(RedBlackTreeTest, MultipleInserts) {
  std::vector<int> values = {5, 3, 7, 1, 9, 4, 6, 8, 2};

  for (int val : values) {
    tree.insert(val);
  }

  EXPECT_EQ(tree.size(), values.size());

  // 验证所有元素都能找到
  for (int val : values) {
    auto it = tree.search(val);
    EXPECT_NE(it, tree.end());
    EXPECT_EQ(*it, val);
  }
}

// 测试重复插入
TEST_F(RedBlackTreeTest, DuplicateInsert) {
  tree.insert(5);
  tree.insert(5);
  tree.insert(5);

  EXPECT_EQ(tree.size(), 1);
}

// 测试顺序插入
TEST_F(RedBlackTreeTest, SequentialInsert) {
  for (int i = 1; i <= 100; ++i) {
    tree.insert(i);
  }

  EXPECT_EQ(tree.size(), 100);

  // 验证顺序
  int expected = 1;
  for (auto it = tree.begin(); it != tree.end(); ++it) {
    EXPECT_EQ(*it, expected++);
  }
  EXPECT_EQ(expected, 101);
}

// 测试逆序插入
TEST_F(RedBlackTreeTest, ReverseInsert) {
  for (int i = 100; i >= 1; --i) {
    tree.insert(i);
  }

  EXPECT_EQ(tree.size(), 100);

  // 验证顺序
  int expected = 1;
  for (auto it = tree.begin(); it != tree.end(); ++it) {
    EXPECT_EQ(*it, expected++);
  }
}

// 测试随机插入
TEST_F(RedBlackTreeTest, RandomInsert) {
  std::vector<int> values;
  for (int i = 1; i <= 1000; ++i) {
    values.push_back(i);
  }

  std::random_device rd;
  std::mt19937 g(rd());
  std::shuffle(values.begin(), values.end(), g);

  for (int val : values) {
    std::cout << "Inserting: " << val << std::endl;
    tree.insert(val);
  }

  EXPECT_EQ(tree.size(), 1000);

  // 验证顺序
  int expected = 1;
  for (auto it = tree.begin(); it != tree.end(); ++it) {
    EXPECT_EQ(*it, expected++);
  }
}

// 测试迭代器
TEST_F(RedBlackTreeTest, Iterator) {
  std::vector<int> values = {5, 3, 7, 1, 9, 4, 6, 8, 2};
  for (int val : values) {
    tree.insert(val);
  }

  // 测试前向迭代
  std::vector<int> result;
  for (auto it = tree.begin(); it != tree.end(); ++it) {
    result.push_back(*it);
  }

  std::sort(values.begin(), values.end());
  EXPECT_EQ(result, values);
}

// 测试迭代器++运算符
TEST_F(RedBlackTreeTest, IteratorIncrement) {
  for (int i = 1; i <= 10; ++i) {
    tree.insert(i);
  }

  auto it = tree.begin();
  for (int i = 1; i <= 10; ++i) {
    EXPECT_EQ(*it, i);
    ++it;
  }
  EXPECT_EQ(it, tree.end());
}

// 测试迭代器--运算符
TEST_F(RedBlackTreeTest, IteratorDecrement) {
  for (int i = 1; i <= 10; ++i) {
    tree.insert(i);
  }

  auto it = tree.search(10);
  for (int i = 10; i >= 1; --i) {
    EXPECT_EQ(*it, i);
    --it;
  }
}

// 测试lower_bound
TEST_F(RedBlackTreeTest, LowerBound) {
  std::vector<int> values = {1, 3, 5, 7, 9};
  for (int val : values) {
    tree.insert(val);
  }

  // 存在的元素
  EXPECT_EQ(*tree.lower_bound(5), 5);

  // 不存在的元素
  EXPECT_EQ(*tree.lower_bound(4), 5);
  EXPECT_EQ(*tree.lower_bound(6), 7);

  // 边界情况
  EXPECT_EQ(*tree.lower_bound(0), 1);
  EXPECT_EQ(*tree.lower_bound(1), 1);
  EXPECT_EQ(tree.lower_bound(10), tree.end());
}

// 测试upper_bound
TEST_F(RedBlackTreeTest, UpperBound) {
  std::vector<int> values = {1, 3, 5, 7, 9};
  for (int val : values) {
    tree.insert(val);
  }

  // 存在的元素
  EXPECT_EQ(*tree.upper_bound(5), 7);

  // 不存在的元素
  EXPECT_EQ(*tree.upper_bound(4), 5);
  EXPECT_EQ(*tree.upper_bound(6), 7);

  // 边界情况
  EXPECT_EQ(*tree.upper_bound(0), 1);
  EXPECT_EQ(tree.upper_bound(9), tree.end());
  EXPECT_EQ(tree.upper_bound(10), tree.end());
}

// 测试删除单个元素
TEST_F(RedBlackTreeTest, RemoveSingle) {
  tree.insert(5);
  EXPECT_TRUE(tree.remove(5));
  EXPECT_TRUE(tree.empty());
  EXPECT_EQ(tree.size(), 0);
  EXPECT_EQ(tree.search(5), tree.end());
}

// 测试删除不存在的元素
TEST_F(RedBlackTreeTest, RemoveNonExistent) {
  tree.insert(5);
  EXPECT_FALSE(tree.remove(10));
  EXPECT_EQ(tree.size(), 1);
}

// 测试删除多个元素
TEST_F(RedBlackTreeTest, RemoveMultiple) {
  std::vector<int> values = {5, 3, 7, 1, 9, 4, 6, 8, 2};
  for (int val : values) {
    tree.insert(val);
  }

  EXPECT_TRUE(tree.remove(5));
  EXPECT_EQ(tree.size(), 8);
  EXPECT_EQ(tree.search(5), tree.end());

  EXPECT_TRUE(tree.remove(1));
  EXPECT_EQ(tree.size(), 7);
  EXPECT_EQ(tree.search(1), tree.end());

  EXPECT_TRUE(tree.remove(9));
  EXPECT_EQ(tree.size(), 6);
  EXPECT_EQ(tree.search(9), tree.end());
}

// 测试删除所有元素
TEST_F(RedBlackTreeTest, RemoveAll) {
  std::vector<int> values = {5, 3, 7, 1, 9, 4, 6, 8, 2};
  for (int val : values) {
    tree.insert(val);
  }

  for (int val : values) {
    EXPECT_TRUE(tree.remove(val));
  }

  EXPECT_TRUE(tree.empty());
  EXPECT_EQ(tree.size(), 0);
}

// 测试顺序删除
TEST_F(RedBlackTreeTest, SequentialRemove) {
  for (int i = 1; i <= 100; ++i) {
    tree.insert(i);
  }

  for (int i = 1; i <= 100; ++i) {
    EXPECT_TRUE(tree.remove(i));
    EXPECT_EQ(tree.size(), 100 - i);
  }

  EXPECT_TRUE(tree.empty());
}

// 测试随机删除
TEST_F(RedBlackTreeTest, RandomRemove) {
  std::vector<int> values;
  for (int i = 1; i <= 100; ++i) {
    values.push_back(i);
    tree.insert(i);
  }

  std::random_device rd;
  std::mt19937 g(rd());
  std::shuffle(values.begin(), values.end(), g);

  for (int val : values) {
    EXPECT_TRUE(tree.remove(val));
  }

  EXPECT_TRUE(tree.empty());
}

// 测试通过迭代器删除
TEST_F(RedBlackTreeTest, RemoveByIterator) {
  std::vector<int> values = {5, 3, 7, 1, 9};
  for (int val : values) {
    tree.insert(val);
  }

  auto it = tree.search(5);
  EXPECT_TRUE(tree.remove(it));
  EXPECT_EQ(tree.size(), 4);
  EXPECT_EQ(tree.search(5), tree.end());
}

// 测试clear
TEST_F(RedBlackTreeTest, Clear) {
  for (int i = 1; i <= 100; ++i) {
    tree.insert(i);
  }

  tree.clear();
  EXPECT_TRUE(tree.empty());
  EXPECT_EQ(tree.size(), 0);
  EXPECT_EQ(tree.begin(), tree.end());
}

// 测试交替插入删除
TEST_F(RedBlackTreeTest, InterleavedInsertRemove) {
  for (int i = 1; i <= 50; ++i) {
    tree.insert(i);
  }

  for (int i = 1; i <= 25; ++i) {
    EXPECT_TRUE(tree.remove(i));
  }
  EXPECT_EQ(tree.size(), 25);

  for (int i = 51; i <= 75; ++i) {
    tree.insert(i);
  }
  EXPECT_EQ(tree.size(), 50);

  // 验证元素
  std::vector<int> expected;
  for (int i = 26; i <= 75; ++i) {
    expected.push_back(i);
  }

  std::vector<int> actual;
  for (auto it = tree.begin(); it != tree.end(); ++it) {
    actual.push_back(*it);
  }

  EXPECT_EQ(actual, expected);
}

// 压力测试
TEST_F(RedBlackTreeTest, StressTest) {
  const int N = 10000;
  std::set<int> reference;
  std::vector<int> values;

  std::random_device rd;
  std::mt19937 g(rd());
  std::uniform_int_distribution<> dis(1, N * 2);

  // 随机插入
  for (int i = 0; i < N; ++i) {
    int val = dis(g);
    tree.insert(val);
    reference.insert(val);
  }

  EXPECT_EQ(tree.size(), reference.size());

  // 验证所有元素
  auto tree_it = tree.begin();
  auto ref_it = reference.begin();

  while (tree_it != tree.end() && ref_it != reference.end()) {
    EXPECT_EQ(*tree_it, *ref_it);
    ++tree_it;
    ++ref_it;
  }

  EXPECT_EQ(tree_it, tree.end());
  EXPECT_EQ(ref_it, reference.end());
}

// 测试插入后的红黑树性质（需要访问内部结构）
TEST_F(RedBlackTreeTest, RedBlackPropertiesAfterInsert) {
  // 这个测试需要访问树的内部结构
  // 由于当前实现没有提供访问方法，这里提供测试框架

  for (int i = 1; i <= 100; ++i) {
    tree.insert(i);
    // EXPECT_TRUE(RBTreeValidator<int>::validate(tree));
  }
}

// 测试删除后的红黑树性质
TEST_F(RedBlackTreeTest, RedBlackPropertiesAfterRemove) {
  for (int i = 1; i <= 100; ++i) {
    tree.insert(i);
  }

  for (int i = 1; i <= 50; ++i) {
    tree.remove(i);
    // EXPECT_TRUE(RBTreeValidator<int>::validate(tree));
  }
}

// 边界条件测试
TEST_F(RedBlackTreeTest, EdgeCases) {
  // 空树上的操作
  EXPECT_EQ(tree.search(1), tree.end());
  EXPECT_FALSE(tree.remove(1));
  EXPECT_EQ(tree.lower_bound(1), tree.end());
  EXPECT_EQ(tree.upper_bound(1), tree.end());

  // 单元素树
  tree.insert(5);
  EXPECT_EQ(*tree.begin(), 5);
  EXPECT_EQ(*tree.lower_bound(5), 5);
  EXPECT_EQ(tree.upper_bound(5), tree.end());

  tree.clear();

  // 两个元素
  tree.insert(3);
  tree.insert(7);
  EXPECT_EQ(*tree.begin(), 3);
  auto it = tree.begin();
  ++it;
  EXPECT_EQ(*it, 7);
}

// 测试不同数据类型
TEST(RedBlackTreeStringTest, StringOperations) {
  RedBlackTree<std::string> tree;

  tree.insert("hello");
  tree.insert("world");
  tree.insert("abc");
  tree.insert("xyz");

  EXPECT_EQ(tree.size(), 4);

  std::vector<std::string> expected = {"abc", "hello", "world", "xyz"};
  std::vector<std::string> actual;

  for (auto it = tree.begin(); it != tree.end(); ++it) {
    actual.push_back(*it);
  }

  EXPECT_EQ(actual, expected);
}

// 测试自定义类型
struct Point {
  int x, y;

  Point(int x = 0, int y = 0) : x(x), y(y) {}

  bool operator<(const Point& other) const {
    if (x != other.x) return x < other.x;
    return y < other.y;
  }

  bool operator>(const Point& other) const { return other < *this; }

  bool operator==(const Point& other) const {
    return x == other.x && y == other.y;
  }

  bool operator!=(const Point& other) const { return !(*this == other); }

  bool operator<=(const Point& other) const { return !(other < *this); }

  bool operator>=(const Point& other) const { return !(*this < other); }
};

TEST(RedBlackTreeCustomTest, CustomTypeOperations) {
  RedBlackTree<Point> tree;

  tree.insert(Point(1, 2));
  tree.insert(Point(3, 4));
  tree.insert(Point(0, 5));

  EXPECT_EQ(tree.size(), 3);

  auto it = tree.search(Point(1, 2));
  EXPECT_NE(it, tree.end());
  EXPECT_EQ((*it).x, 1);
  EXPECT_EQ((*it).y, 2);
}

// 性能基准测试（可选）
TEST(RedBlackTreePerformance, InsertPerformance) {
  RedBlackTree<int> tree;
  const int N = 100000;

  auto start = std::chrono::high_resolution_clock::now();

  for (int i = 0; i < N; ++i) {
    tree.insert(i);
  }

  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

  std::cout << "Insert " << N << " elements took " << duration.count() << " ms "
            << std::endl;
  EXPECT_EQ(tree.size(), N);
}

TEST(RedBlackTreePerformance, SearchPerformance) {
  RedBlackTree<int> tree;
  const int N = 100000;

  for (int i = 0; i < N; ++i) {
    tree.insert(i);
  }

  auto start = std::chrono::high_resolution_clock::now();

  for (int i = 0; i < N; ++i) {
    EXPECT_NE(tree.search(i), tree.end());
  }

  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

  std::cout << "Search " << N << " elements took " << duration.count() << " ms "
            << std::endl;
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}