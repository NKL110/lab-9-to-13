#pragma once // 같은 헤더가 여러 번 포함되어도 한 번만 처리
#include "student.h"
// Lab 9: student 한 개의 동적 메모리 소유 (Rule of Five).
namespace LeeNaKyung2593202 {

class studentPtr {
    student* ptr; // private: 학생 객체 주소 저장. 학생 자체가 아님
public:
    // p는 main에서 넘기는 new student(...)의 주소
    // explicit: 의도치 않은 자동 형변환 방지. 기본값 nullptr
    explicit studentPtr(student* p = nullptr) : ptr(p) {}
    // 객체가 사라질 때 소유한 메모리 해제. delete nullptr도 안전
    ~studentPtr() { delete ptr; /* 기존에 소유하던 학생 삭제 */ }
    // 깊은 복사: 새 객체를 만들어 내용 복사
    // copy는 복사 원본의 별명. const&라 원본 수정/불필요한 복사 없음
    studentPtr(const studentPtr& copy) : ptr(nullptr) {
        if (copy.ptr) ptr = new student(*copy.ptr); // *는 주소가 가리키는 학생 값, new로 별도 객체 생성
    }
    // 이미 만들어진 객체에 대입: a = b
    studentPtr& operator=(const studentPtr& copy) {
        if (this != &copy) { // this: 내 주소, &copy: 상대 주소. 자기 대입 방지
            // 먼저 복사한 뒤 기존 메모리 해제
            student* temp = nullptr; // 새 메모리 주소 임시 보관
            if (copy.ptr) temp = new student(*copy.ptr);
            delete ptr; /* 기존에 소유하던 학생 삭제 */
            ptr = temp; // 이제 새 학생을 소유
        }
        return *this; // 대입 결과로 자기 객체 반환 (a=b=c 가능)
    }
    // 이동: 주소만 넘기고 원본은 nullptr
    // &&: 이동할 원본을 받는 rvalue 참조. noexcept: 예외를 던지지 않음
    studentPtr(studentPtr&& other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr; // 원본 소유권 제거, 이중 delete 방지
    }
    // 이동 대입: 기존 내 메모리는 삭제하고 상대 주소를 넘겨받음
    studentPtr& operator=(studentPtr&& other) noexcept {
        if (this != &other) {
            delete ptr; /* 기존에 소유하던 학생 삭제 */
            ptr = other.ptr; // new 없이 주소만 전달
            other.ptr = nullptr; // 원본 소유권 제거, 이중 delete 방지
        }
        return *this; // 대입 결과로 자기 객체 반환 (a=b=c 가능)
    }
    void print() const {
        if (ptr) ptr->print(); // ptr->print() == (*ptr).print()
        else std::cout << "no data (nullptr)\n";
    }
};

} // namespace
