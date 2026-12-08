#pragma once // 같은 헤더가 여러 번 포함되어도 한 번만 처리
#include "student.h"
// Lab 12~13: 공개 상속, 부모 생성자, 함수 재정의, 다형성.
namespace LeeNaKyung2593202 {

// studentUniversity는 student의 자식. 부모 public 멤버를 그대로 사용 가능
class studentUniversity : public student {

private:
    std::string major; // 부모에는 없는 자식 전용 전공 정보

    // 빈 전공 또는 숫자로 시작하는 전공은 잘못된 값
    void testMajor() {
        if (major.empty() ||
            (major[0] >= '0' && major[0] <= '9')) {
            std::cout << "Invalid major\n";
            std::exit(1);
        }
    }

public:
    // 자식 생성자: 먼저 부모 부분을 초기화한 다음 major 초기화
    studentUniversity(
        const std::string& n = "no name yet",
        int d = 1234567,
        int s = 0,
        const std::string& m = "no major yet")
        : student{n, d, s}, major{m} // 부모 생성자 호출, 자식 멤버 초기화
        {
        testMajor();
    }

    const std::string& getMajor() const {
        return major;
    }

    void setMajor(const std::string& m) {
        major = m;
        testMajor();
    }

    // override: 부모의 virtual print와 동일한 시그니처인지 컴파일 시 확인
    void print(std::ostream& os = std::cout) const override{
        student::print(os); // 부모 print를 명시적으로 호출 (재귀 방지)
        os << "Major: " << major << "\n";
    }

    // 자식 출력 연산자: 자식 print를 통해 전공까지 출력
    friend std::ostream& operator<<(std::ostream& os,
                                   const studentUniversity& s) {
        s.print(os);
        return os;
    }

    // 자식 입력 연산자: 부모의 정보를 먼저 읽고 전공 추가 입력
    friend std::istream& operator>>(std::istream& is,
                                   studentUniversity& s) {
        s.student::input(is); // 부모의 input 호출
        if (!is) return is;

        std::cout << "Enter Major: ";
        if (!std::getline(is >> std::ws, s.major)) return is;
        s.testMajor();

        return is;
    }
};

} // namespace
