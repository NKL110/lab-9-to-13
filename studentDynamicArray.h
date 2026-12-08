#pragma once // 같은 헤더가 여러 번 포함되어도 한 번만 처리
#include "student.h"
// Lab 10: 학생 여러 명의 동적 배열. Lab 9와 비교하며 암기.
namespace LeeNaKyung2593202 {

class studentDynamicArray {
    int n; // 배열 원소 개수
    student* a; // 배열 첫 원소의 주소
public:
    // 생성자: 기본 10명. n과 a를 먼저 초기화
    studentDynamicArray(int size = 10) : n(size), a(nullptr) {
        if (n < 0) std::exit(1);
        if (n > 0) a = new student[n]; // 학생 n명 기본 생성자 호출
    }
    // new[]와 delete[]는 반드시 짝을 이룸
    ~studentDynamicArray() { delete[] a; /* 기존 배열 전체 해제 */ }
    // 복사 생성: 원본 크기만큼 새 배열 할당
    studentDynamicArray(const studentDynamicArray& copy)
        : studentDynamicArray(copy.n) // 위 생성자 재사용 (위임 생성자)
        {
        for (int i = 0; i < n; ++i) a[i] = copy.a[i]; // 원소별 깊은 복사, ++i 필수
    }
    // 복사 대입: 기존 배열 삭제 후 새 배열 할당 및 원소 복사
    studentDynamicArray& operator=(const studentDynamicArray& copy) {
        if (this != &copy) {
            delete[] a; /* 기존 배열 전체 해제 */
            a = nullptr; // 삭제된 주소를 계속 가리키지 않도록
            n = 0;
            if (copy.a) {
                a = new student[copy.n];
                n = copy.n;
                for (int i = 0; i < n; ++i) a[i] = copy.a[i]; // 원소별 깊은 복사, ++i 필수
            }
        }
        return *this; // if 밖에 있어야 자기 대입 때에도 반환
    }
    // 이동 생성: 크기와 주소만 가져오면 됨 (반복문 없음)
    studentDynamicArray(studentDynamicArray&& other) noexcept
        : n(other.n), a(other.a) {
        other.n = 0; // 원본 배열은 비어 있음
        other.a = nullptr; // 원본 소멸 시 중복 해제 방지 // 삭제된 주소를 계속 가리키지 않도록
    }
    // 이동 대입: 이미 존재하는 배열을 정리한 후 소유권 이전
    studentDynamicArray& operator=(studentDynamicArray&& other) noexcept {
        if (this != &other) {
            delete[] a; /* 기존 배열 전체 해제 */
            n = other.n;
            a = other.a;
            other.n = 0; // 원본 배열은 비어 있음
            other.a = nullptr; // 원본 소멸 시 중복 해제 방지 // 삭제된 주소를 계속 가리키지 않도록
        }
        return *this; // if 밖에 있어야 자기 대입 때에도 반환
    }
    // obj[i]를 사용할 수 있게 함. & 반환이라 obj[i] = student(...) 가능
    student& operator[](int i) {
        if (i < 0 || i >= n) {
            std::cout << "illegal index\n";
            std::exit(1);
        }
        return a[i]; // 실제 배열 원소의 참조 반환
    }
    // 배열 원소를 순서대로 출력. 객체를 수정하지 않으므로 const
    void printAll() const {
        if (!a) std::cout << "no data\n";
        for (int i = 0; i < n; ++i) std::cout << a[i];
    }
};

} // namespace
