#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define DATA_SIZE 10000 // 데이터 크기 (N)
#define MAX_VALUE 1000000 // 데이터 최댓값
#define RUN_COUNT 100 // 평균을 위한 실행 횟수

// 비교 횟수를 저장하는 전역 변수 (함수의 반환 값 외에 카운팅을 위해 사용)
long long comparison_count;

// 데이터 배열을 무작위 값으로 초기화
void generate_random_data(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        // 0 ~ 1,000,000 사이의 무작위 값
        arr[i] = rand() % (MAX_VALUE + 1);
    }
}

// =======================================================
// 1. 단순 삽입 정렬 (Simple Insertion Sort)
// =======================================================
void insertion_sort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        // 비교 횟수 카운트: key와 arr[j]를 비교할 때마다 카운트
        while (j >= 0) {
            comparison_count++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                j = j - 1;
            }
            else {
                break; // 정지 조건에도 비교 횟수 1회 포함
            }
        }
        arr[j + 1] = key;
    }
}

// =======================================================
// 2. 쉘 정렬 - 기본 간격 (N/2, N/4, ...)
// =======================================================
void shell_sort_basic(int arr[], int n) {
    // 간격을 n/2, n/4, ... , 1로 설정
    for (int gap = n / 2; gap > 0; gap /= 2) {
        // gap-삽입 정렬 수행
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j = i;

            while (j >= gap) {
                comparison_count++; // arr[j - gap]과 temp를 비교
                if (arr[j - gap] > temp) {
                    arr[j] = arr[j - gap];
                    j -= gap;
                }
                else {
                    break; // 정지 조건에도 비교 횟수 1회 포함
                }
            }
            arr[j] = temp;
        }
    }
}

// =======================================================
// 3. 쉘 정렬 - 최적화 간격 (Knuth's sequence: 1, 4, 13, 40, ...)
// =======================================================
void shell_sort_knuth(int arr[], int n) {
    int h = 1;

    // Knuth 간격 시퀀스 생성 (h = 3*h + 1)
    while (h < n / 3) {
        h = 3 * h + 1;
    }

    // h, h/3, h/9, ... , 1로 간격을 줄여가며 gap-삽입 정렬 수행
    while (h >= 1) {
        for (int i = h; i < n; i++) {
            int temp = arr[i];
            int j = i;

            while (j >= h) {
                comparison_count++; // arr[j - h]와 temp를 비교
                if (arr[j - h] > temp) {
                    arr[j] = arr[j - h];
                    j -= h;
                }
                else {
                    break; // 정지 조건에도 비교 횟수 1회 포함
                }
            }
            arr[j] = temp;
        }
        h /= 3; // 다음 간격으로 이동
    }
}

int main() {
    // 무작위 시드 설정
    srand((unsigned int)time(NULL));

    // 평균 비교 횟수 누적 변수
    long long total_comp_insertion = 0;
    long long total_comp_shell_basic = 0;
    long long total_comp_shell_knuth = 0;

    // 임시 배열 및 원본 데이터 배열
    int data[DATA_SIZE];
    int temp_arr[DATA_SIZE];

    printf("### 정렬 알고리즘 비교 분석 (N = %d) ###\n", DATA_SIZE);
    printf("--- (100회 실행 평균) ---\n\n");

    // 100회 실행
    for (int k = 0; k < RUN_COUNT; k++) {
        // 1. 새로운 무작위 데이터 생성
        generate_random_data(data, DATA_SIZE);

        // 2. 단순 삽입 정렬
        comparison_count = 0;
        // 원본 데이터를 복사하여 사용
        for (int i = 0; i < DATA_SIZE; i++) temp_arr[i] = data[i];
        insertion_sort(temp_arr, DATA_SIZE);
        total_comp_insertion += comparison_count;

        // 3. 쉘 정렬 (기본 간격)
        comparison_count = 0;
        // 원본 데이터를 복사하여 사용
        for (int i = 0; i < DATA_SIZE; i++) temp_arr[i] = data[i];
        shell_sort_basic(temp_arr, DATA_SIZE);
        total_comp_shell_basic += comparison_count;

        // 4. 쉘 정렬 (최적화 간격 - Knuth)
        comparison_count = 0;
        // 원본 데이터를 복사하여 사용
        for (int i = 0; i < DATA_SIZE; i++) temp_arr[i] = data[i];
        shell_sort_knuth(temp_arr, DATA_SIZE);
        total_comp_shell_knuth += comparison_count;
    }

    // 평균 비교 횟수 계산 및 출력
    double avg_comp_insertion = (double)total_comp_insertion / RUN_COUNT;
    double avg_comp_shell_basic = (double)total_comp_shell_basic / RUN_COUNT;
    double avg_comp_shell_knuth = (double)total_comp_shell_knuth / RUN_COUNT;

    printf("1. 단순 삽입 정렬 (Simple Insertion Sort)\n");
    printf("   -> 평균 비교 횟수: %.0f\n", avg_comp_insertion);
    printf("   -> 이론적 시간 복잡도: O(N^2)\n\n");

    printf("2. 쉘 정렬 (Shell Sort) - 기본 간격 (N/2, N/4, ...)\n");
    printf("   -> 평균 비교 횟수: %.0f\n", avg_comp_shell_basic);
    printf("   -> 이론적 시간 복잡도: O(N^2) ~ O(N^1.5) \n\n");

    printf("3. 쉘 정렬 (Shell Sort) - 최적화 간격 (Knuth: 3k+1)\n");
    printf("   -> 평균 비교 횟수: %.0f\n", avg_comp_shell_knuth);
    printf("   -> 이론적 시간 복잡도: O(N^1.5) ~ O(N^1.25)\n");

    return 0;
}