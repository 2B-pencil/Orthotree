#include "OrthoTree/include/OrthoTree.h"

using namespace OrthoTree;

int main()
{
  // 准备测试数据
  auto box2des = std::vector<BoundingBox2D>{
    { { 0.0, 0.0 }, { 1.0, 1.0 } },
    { { 1.0, 1.0 }, { 2.0, 2.0 } },
    { { 2.0, 2.0 }, { 3.0, 3.0 } },
    { { 0.5, 0.5 }, { 1.5, 1.5 } },
  };

  auto spaceBox = BoundingBox2D{ { 0.0, 0.0 }, { 4.0, 4.0 } }; // 手动指定空间范围
  depth_t maxDepth = 4;     // 最大树深
  size_t  maxElemInNode = 4; // 节点最大元素数

  // ===========================================================
  // 一、动态树（DynamicHashOrthoTreeCore）
  //     别名：QuadtreeBox = QuadtreeBoxs<true>（loose）
  //           QuadtreeBoxs<false>（tight）
  // ===========================================================

  // ---- 1. 构造函数（最简，不可控模板参数）----

  // 1a. 仅传数据，自动推算深度和空间范围
  auto ot1 = QuadtreeBox(box2des);

  // 1b. 指定最大深度
  auto ot2 = QuadtreeBox(box2des, maxDepth);

  // 1c. 指定最大深度 + 空间范围 + 节点容量
  auto ot3 = QuadtreeBox(box2des, maxDepth, spaceBox, maxElemInNode);

  // 1d. ExecMode 作为第一个参数（并行构建）
  auto ot4 = QuadtreeBox(ParExec{}, box2des);
  auto ot5 = QuadtreeBox(ParExec{}, box2des, maxDepth, spaceBox, maxElemInNode);

  // 1e. tight 树（loose factor = 1.0）
  auto ot6 = QuadtreeBoxs<false>(box2des);
  auto ot7 = QuadtreeBoxs<false>(ParExec{}, box2des, maxDepth, spaceBox, maxElemInNode);

  // ---- 2. 成员函数 Create（可控全部模板参数）----

  // 2a. 默认（SeqExec，不跳过越界检查）
  QuadtreeBox ot8;
  ot8.Create(box2des);

  // 2b. 并行构建
  QuadtreeBox ot9;
  ot9.Create<ParExec>(box2des);

  // 2c. 跳过越界检查（确保数据在空间范围内时性能更好）
  QuadtreeBox ot10;
  ot10.Create<SeqExec, true>(box2des);

  // 2d. 全参数
  QuadtreeBox ot11;
  ot11.Create<ParExec, true>(box2des, maxDepth, spaceBox, maxElemInNode);

  // 2e. tight 树
  QuadtreeBoxs<false> ot12;
  ot12.Create<SeqExec, true>(box2des);

  // ---- 3. 静态函数 Create（可控全部模板参数，需传 tree 引用）----

  // 3a. 默认
  QuadtreeBox ot13;
  QuadtreeBox::Create(ot13, box2des);

  // 3b. 并行 + 跳过越界检查
  QuadtreeBox ot14;
  QuadtreeBox::Create<ParExec, true>(ot14, box2des);

  // 3c. tight 树（注意 tree 和 MyTree 类型必须一致）
  using MyTree = QuadtreeBoxs<false>;
  MyTree ot15;
  MyTree::template Create<SeqExec, true>(ot15, box2des);

  // ===========================================================
  // 二、动态树 Managed（OrthoTreeManaged，自持数据所有权）
  //     别名：QuadtreeBoxM  = Managed<QuadtreeBox>（loose）
  //           QuadtreeBoxMs<IS_LOOSE> 可选 tight/loose
  // ===========================================================

  // ---- 4. 静态工厂 Create（返回对象本身，旧版风格的最接近替代）----

  // 4a. 传 span（内部拷贝一份）
  auto ot16 = QuadtreeBoxM::Create(box2des);

  // 4b. 传 const ref（拷贝）
  auto ot17 = QuadtreeBoxM::Create<ParExec>(box2des);

  // 4c. 传 rvalue（move，零拷贝）
  auto box2des_copy = box2des; // 保留原数据
  auto ot18 = QuadtreeBoxM::Create(std::move(box2des_copy));

  // 4d. tight Managed 树
  auto ot19 = QuadtreeBoxMs<false>::Create<ParExec>(box2des);

  // ---- 5. Managed 构造函数 ----

  // 5a. 最简
  auto ot20 = QuadtreeBoxM(box2des);

  // 5b. 全参数
  auto ot21 = QuadtreeBoxM(box2des, maxDepth, spaceBox, maxElemInNode);

  // 5c. 并行构建（ExecMode 末尾传入）
  auto ot22 = QuadtreeBoxM(box2des, maxDepth, spaceBox, maxElemInNode, ParExec{});

  // ===========================================================
  // 三、静态树（StaticLinearOrthoTreeCore）
  //     别名：StaticQuadtreeBox  = StaticQuadtreeBoxs<true>（loose）
  //           StaticQuadtreeBoxs<false>（tight）
  //     StaticManaged：StaticQuadtreeBoxM
  // ===========================================================

  // ---- 6. 构造函数 ----

  auto ot23 = StaticQuadtreeBox(box2des);
  auto ot24 = StaticQuadtreeBox(ParExec{}, box2des, maxDepth, spaceBox, maxElemInNode);
  auto ot25 = StaticQuadtreeBoxs<false>(box2des);

  // ---- 7. 成员函数 Create ----

  StaticQuadtreeBox ot26;
  ot26.Create<ParExec, true>(box2des, maxDepth, spaceBox, maxElemInNode);

  // ---- 8. 静态函数 Create ----

  StaticQuadtreeBox ot27;
  StaticQuadtreeBox::Create<SeqExec, true>(ot27, box2des);

  // ---- 9. Static Managed ----

  auto ot28 = StaticQuadtreeBoxM::Create(box2des);
  auto ot29 = StaticQuadtreeBoxM::Create<ParExec>(box2des);
  auto ot30 = StaticQuadtreeBoxM(box2des, maxDepth, spaceBox, maxElemInNode);

  return 0;
}

/*
===========================================================
创建方式总览
===========================================================

┌──────────────────┬──────────────┬──────────────────────────────────────┬──────────────┐
│ 方式             │ 类型         │ 写法                                 │ 可控参数     │
├──────────────────┼──────────────┼──────────────────────────────────────┼──────────────┤
│ 构造函数         │ 动态/静态    │ QuadtreeBox(box2des)                 │ 无           │
│                  │              │ QuadtreeBox(ParExec{}, box2des, ...) │ ExecMode     │
├──────────────────┼──────────────┼──────────────────────────────────────┼──────────────┤
│ 成员 Create      │ 动态/静态    │ tree.Create<E, B>(box2des, ...)      │ ExecMode     │
│                  │              │                                      │ InModelSpace │
├──────────────────┼──────────────┼──────────────────────────────────────┼──────────────┤
│ 静态 Create      │ 动态/静态    │ Tree::Create<E, B>(tree, box2des)    │ ExecMode     │
│                  │              │                                      │ InModelSpace │
├──────────────────┼──────────────┼──────────────────────────────────────┼──────────────┤
│ Managed 静态     │ Managed      │ TreeM::Create<E>(box2des)            │ ExecMode     │
│ Create（推荐）   │              │ 返回对象，旧版风格最接近替代         │              │
├──────────────────┼──────────────┼──────────────────────────────────────┼──────────────┤
│ Managed 构造函数 │ Managed      │ TreeM(box2des, depth, box, num, E{}) │ ExecMode     │
└──────────────────┴──────────────┴──────────────────────────────────────┴──────────────┘

注意事项：
- QuadtreeBox    = QuadtreeBoxs<true>  loose factor=2.0，节点有重叠，适合射线拾取
- QuadtreeBoxs<false>                  loose factor=1.0，节点无重叠，标准四叉树
- Managed 版自持数据所有权（内部 vector），非 Managed 版只持 span 视图
- 静态 Create 的第一个参数 tree 类型必须与调用类型完全一致，不可混用
- ARE_ENTITIES_SURELY_IN_MODELSPACE=true 跳过越界过滤，数据确定在空间内时更快
*/