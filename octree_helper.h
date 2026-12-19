#pragma once
// Delegates the getChains family of functions to the shared ChainFinder module.
// The authoritative implementations live in chainquery/include/ChainFinder.h.
#include "../chainquery/include/ChainFinder.h"

namespace OrthoTree
{
  // ===========================================================================
  // Re-export ChainFinder utilities under the OrthoTree namespace for backward
  // compatibility.
  //
  // Naming follows the ChainFinder module:
  //   getChains  --  vector-based, contiguous IDs, recommended single-thread
  //   getChainsSparse  --  unordered_map-based, arbitrary IDs, fallback
  //   getChainsParallel  --  vector-based, contiguous IDs, recommended OpenMP
  //   getChainsSparseParallel  --  unordered_map-based, arbitrary IDs, OpenMP
  //   getChainsPointerJump  --  Shiloach-Vishkin pointer jumping, alternative
  //
  // Removed (obsolete after benchmarking): getChains2/getChains3
  // (std::thread sharding) and the getChainsNew/getChainsParallelNew aliases.
  // ===========================================================================
  template<typename T>
  static bool getChains(const std::vector<std::pair<T, T>>& pairs, std::vector<std::vector<T>>& chains)
  {
    return ChainFinder::getChains(pairs, chains);
  }

  template<typename T>
  static bool getChainsSparse(const std::vector<std::pair<T, T>>& pairs, std::vector<std::vector<T>>& chains)
  {
    return ChainFinder::getChainsSparse(pairs, chains);
  }

  using ChainFinder::UnionFind;

#ifdef _OPENMP
  template<typename T>
  static bool getChainsParallel(const std::vector<std::pair<T, T>>& pairs, std::vector<std::vector<T>>& chains)
  {
    return ChainFinder::getChainsParallel(pairs, chains);
  }

  template<typename T>
  static bool getChainsSparseParallel(const std::vector<std::pair<T, T>>& pairs, std::vector<std::vector<T>>& chains)
  {
    return ChainFinder::getChainsSparseParallel(pairs, chains);
  }

  // Alternative parallel strategy (Shiloach-Vishkin pointer jumping).
  template<typename T>
  static bool getChainsPointerJump(const std::vector<std::pair<T, T>>& pairs, std::vector<std::vector<T>>& chains)
  {
    return ChainFinder::getChainsPointerJump(pairs, chains);
  }
#endif // _OPENMP

} // namespace OrthoTree
