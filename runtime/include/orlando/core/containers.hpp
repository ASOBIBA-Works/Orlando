/**
 * @file
 * @brief 엔진 전역에서 사용하는 컨테이너, 문자열, 뷰 타입 별칭을 선언합니다.
 */

#pragma once

#include <array>
#include <deque>
#include <forward_list>
#include <functional>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <span>
#include <stack>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "types.hpp"

namespace orlando
{
    /**
     * @brief 크기가 고정된 연속 메모리 배열 컨테이너입니다.
     * @tparam TElement 원소 타입입니다.
     * @tparam N 배열의 고정 원소 개수입니다.
     */
    template <typename TElement, Size N>
    using Array = std::array<TElement, N>;

    /**
     * @brief 동적으로 크기가 조절되는 연속 메모리 배열 컨테이너입니다.
     * @tparam TElement 원소 타입입니다.
     */
    template <typename TElement>
    using List = std::pmr::vector<TElement>;

    /**
     * @brief 양방향 탐색과 삽입·삭제를 지원하는 연결 리스트 컨테이너입니다.
     * @tparam TElement 원소 타입입니다.
     */
    template <typename TElement>
    using LinkedList = std::pmr::list<TElement>;

    /**
     * @brief 단방향 탐색과 삽입·삭제를 지원하는 연결 리스트 컨테이너입니다.
     * @tparam TElement 원소 타입입니다.
     */
    template <typename TElement>
    using ForwardLinkedList = std::pmr::forward_list<TElement>;

    /**
     * @brief 양쪽 끝에서의 삽입·삭제가 효율적인 동적 시퀀스 컨테이너입니다.
     * @tparam TElement 원소 타입입니다.
     */
    template <typename TElement>
    using Deque = std::pmr::deque<TElement>;

    /**
     * @brief 키를 기준으로 정렬되는 유일 키-값 연관 컨테이너입니다.
     * @tparam TKey 키 타입입니다.
     * @tparam TValue 값 타입입니다.
     * @tparam TCompare 키 정렬 비교자 타입입니다.
     */
    template <typename TKey, typename TValue, typename TCompare = std::less<TKey>>
    using Map = std::pmr::map<TKey, TValue, TCompare>;

    /**
     * @brief 키를 기준으로 정렬되며 중복 키를 허용하는 키-값 연관 컨테이너입니다.
     * @tparam TKey 키 타입입니다.
     * @tparam TValue 값 타입입니다.
     * @tparam TCompare 키 정렬 비교자 타입입니다.
     */
    template <typename TKey, typename TValue, typename TCompare = std::less<TKey>>
    using MultiMap = std::pmr::multimap<TKey, TValue, TCompare>;

    /**
     * @brief 원소를 정렬해 보관하는 유일 집합 컨테이너입니다.
     * @tparam TElement 원소 타입입니다.
     * @tparam TCompare 원소 정렬 비교자 타입입니다.
     */
    template <typename TElement, typename TCompare = std::less<TElement>>
    using Set = std::pmr::set<TElement, TCompare>;

    /**
     * @brief 원소를 정렬해 보관하며 중복을 허용하는 집합 컨테이너입니다.
     * @tparam TElement 원소 타입입니다.
     * @tparam TCompare 원소 정렬 비교자 타입입니다.
     */
    template <typename TElement, typename TCompare = std::less<TElement>>
    using MultiSet = std::pmr::multiset<TElement, TCompare>;

    /**
     * @brief 해시 기반으로 조회하는 유일 키-값 연관 컨테이너입니다.
     * @tparam TKey 키 타입입니다.
     * @tparam TValue 값 타입입니다.
     * @tparam THash 키 해시 함수 객체 타입입니다.
     * @tparam TKeyEqual 키 동등 비교 함수 객체 타입입니다.
     */
    template <typename TKey,
              typename TValue,
              typename THash     = std::hash<TKey>,
              typename TKeyEqual = std::equal_to<TKey>>
    using HashMap = std::pmr::unordered_map<TKey, TValue, THash, TKeyEqual>;

    /**
     * @brief 해시 기반으로 조회하며 중복 키를 허용하는 키-값 연관 컨테이너입니다.
     * @tparam TKey 키 타입입니다.
     * @tparam TValue 값 타입입니다.
     * @tparam THash 키 해시 함수 객체 타입입니다.
     * @tparam TKeyEqual 키 동등 비교 함수 객체 타입입니다.
     */
    template <typename TKey,
              typename TValue,
              typename THash     = std::hash<TKey>,
              typename TKeyEqual = std::equal_to<TKey>>
    using HashMultiMap = std::pmr::unordered_multimap<TKey, TValue, THash, TKeyEqual>;

    /**
     * @brief 해시 기반으로 조회하는 유일 집합 컨테이너입니다.
     * @tparam TElement 원소 타입입니다.
     * @tparam THash 원소 해시 함수 객체 타입입니다.
     * @tparam TKeyEqual 원소 동등 비교 함수 객체 타입입니다.
     */
    template <typename TElement, typename THash = std::hash<TElement>, typename TKeyEqual = std::equal_to<TElement>>
    using HashSet = std::pmr::unordered_set<TElement, THash, TKeyEqual>;

    /**
     * @brief 해시 기반으로 조회하며 중복을 허용하는 집합 컨테이너입니다.
     * @tparam TElement 원소 타입입니다.
     * @tparam THash 원소 해시 함수 객체 타입입니다.
     * @tparam TKeyEqual 원소 동등 비교 함수 객체 타입입니다.
     */
    template <typename TElement, typename THash = std::hash<TElement>, typename TKeyEqual = std::equal_to<TElement>>
    using HashMultiSet = std::pmr::unordered_multiset<TElement, THash, TKeyEqual>;

    /**
     * @brief 후입선출(LIFO) 접근을 제공하는 컨테이너 어댑터입니다.
     * @tparam TElement 원소 타입입니다.
     * @tparam TContainer 내부 저장소 컨테이너 타입입니다.
     */
    template <typename TElement, typename TContainer = Deque<TElement>>
    using Stack = std::stack<TElement, TContainer>;

    /**
     * @brief 선입선출(FIFO) 접근을 제공하는 컨테이너 어댑터입니다.
     * @tparam TElement 원소 타입입니다.
     * @tparam TContainer 내부 저장소 컨테이너 타입입니다.
     */
    template <typename TElement, typename TContainer = Deque<TElement>>
    using Queue = std::queue<TElement, TContainer>;

    /**
     * @brief 우선순위가 높은 원소를 먼저 꺼내는 컨테이너 어댑터입니다.
     * @tparam TElement 원소 타입입니다.
     * @tparam TContainer 내부 저장소 컨테이너 타입입니다.
     * @tparam TCompare 원소 우선순위 비교자 타입입니다.
     */
    template <typename TElement,
              typename TContainer = List<TElement>,
              typename TCompare   = std::less<typename TContainer::value_type>>
    using PriorityQueue = std::priority_queue<TElement, TContainer, TCompare>;

    /**
     * @brief 동적으로 크기가 조절되는 문자열 컨테이너입니다.
     */
    using String = std::pmr::string;

    /**
     * @brief 소유권 없이 문자 시퀀스를 참조하는 읽기 전용 뷰입니다.
     */
    using StringView = std::string_view;

    /**
     * @brief 소유권 없이 연속된 메모리 범위를 참조하는 뷰입니다.
     * @tparam TElement 원소 타입입니다.
     * @tparam Extent 참조 범위의 고정 길이(동적일 경우 `std::dynamic_extent`)입니다.
     */
    template <typename TElement, Size Extent = std::dynamic_extent>
    using Span = std::span<TElement, Extent>;
} // namespace orlando
