
def merge_sort(a):
    #배열 길이가 1이하면 분할 끝
    if len(a) <= 1:
        return a

    # 배열을 반으로 나눔
    mid = len(a) // 2

    # 왼쪽 배열 merge_sort 재귀
    left = merge_sort(a[:mid])

    # 오른쪽 배열 merge_sort 재귀
    right = merge_sort(a[mid:])

    #왼쪽과 오른쪽 배열 합병
    return merge(left, right)


#합병 함수 정의
def merge(left, right):
    #결과 배열
    result = []

    #왼쪽 인덱스,오른쪽 인덱스
    i = j = 0

    # 두 배열을 병합,,, 왼쪽 인덱스나 오른쪽 인덱스 둘다 각각의 배열 크기를 초과하지 않을 때까지 반복
    while i < len(left) and j < len(right):
        #왼쪽이 오른쪽보다 작을 때
        if left[i] < right[j]:
            result.append(left[i])
            i += 1
        #아닐 때
        else:
            result.append(right[j])
            j += 1


    # 왼쪽 배열에 값 남아 있을 때
    if(i<len(left)):
        result.extend(left[i:])

    # 오른쪽 배열에 값 남아 있을 때
    if(j<len(right)):
        result.extend(right[j:])

    return result


# 입력 처리
if __name__ == "__main__":
    import sys

    input = sys.stdin.read
    data = input().split()

    #원소 개수
    n = int(data[0])

    #입력 중 n개, 정렬될 배열
    a = list(map(int, data[1:n+1]))

    #merge sort 실행
    merge_array = merge_sort(a)

    print(" ".join(map(str, merge_array)))