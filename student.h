#pragma once // 같은 헤더가 여러 번 포함되어도 한 번만 처리
#include <string>
#include <iostream>
#include <cstdlib>
#include <iomanip>
// 공통 부모 클래스. Lab 11 스트림, Lab 12 protected, Lab 13 virtual.
namespace LeeNaKyung2593202 {

class student {

protected: // 외부 접근 불가, 자식 클래스는 접근 가능
    std::string name{}; // {}는 기본값 초기화 (빈 문자열)
    int id{}; // 학번, 초기값 0
    int score{}; // 점수, 초기값 0
    char grade{}; // 학점 문자

    // 학번이 7자리인지 검사. 잘못되면 프로그램 종료
    void testId() {
        if (id < 1000000 || id > 9999999) {
            std::cout << "Invalid ID\n";
            std::exit(1);
        }
    }

    // 점수 유효 범위 확인
    void testScore() {
        if (score < 0 || score > 100) {
            std::cout << "Invalid score\n";
            std::exit(1);
        }
    }

    // score를 기준으로 grade 계산
    void calGrade() {
        if (score >= 90) grade = 'A';
        else if (score >= 80) grade = 'B';
        else if (score >= 70) grade = 'C';
        else if (score >= 60) grade = 'D';
        else grade = 'F';
    }

public:
    
    // Lab 13: 부모 포인터로 delete할 때 자식 소멸자도 호출
    virtual ~student() {std::cout<<"~student() destructor\n";}
    // 생성자: 클래스명과 동일, 반환형 없음. &는 참조 전달
    // 기본 인자 덕분에 student s; 도 가능
    student(const std::string& n = "no name yet",
            int d = 1234567, int s = 0)
        // 초기화 리스트: 멤버변수를 생성과 동시에 초기화
        : name{n}, id{d}, score{s} {
        testId();
        testScore();
        calGrade();
    }

    // is는 입력 스트림의 별명: cin 또는 파일 입력 스트림을 받을 수 있음
    // input()처럼 인자를 생략하면 cin 사용. 값을 변경하므로 const 없음
    void input(std::istream& is = std::cin) {
        std::cout << "Enter name: ";
        // ws: 앞쪽 공백/줄바꿈 제거, getline: 이름 한 줄 읽기
        // 읽기에 실패하면 바로 반환하여 EOF에서 잘못된 검사를 방지
        if (!std::getline(is >> std::ws, name)) return;

        std::cout << "Enter id: ";
        if (!(is >> id)) return;
        testId();

        std::cout << "Enter score: ";
        if (!(is >> score)) return;
        testScore();

        calGrade();
    }

    // cin >> s 또는 fin >> s 를 가능하게 하는 비멤버 friend 함수
    // student&는 원본 변경, istream& 반환은 연속 입력을 가능하게 함
    friend std::istream& operator>>(std::istream& is, student& s) {
        s.input(is); // 입력하는 실제 일은 input에 맡김
        return is;
    }

    void setName(const std::string& n) { name = n; }
    void setId(int d) { id = d; testId(); }
    void setScore(int s) { score = s; testScore(); calGrade(); }
    void setGrade(char g) { grade = g; }

    // Lab 13: 실제 객체 종류에 맞는 print 선택
    // ostream&: cout뿐 아니라 fout에도 출력 가능. const: 객체 내용 변경 안 함
    virtual void print(std::ostream& os = std::cout) const {
        // setfill: 빈 칸을 채울 문자, setw: 바로 다음 항목의 최소 폭
        os << std::setfill(' ')
           << std::setw(15) << name
           << "(" << id << "):"
           << std::setw(3) << score
           << "(" << grade << ")\n";
    }

    // cout << s, fout << s 모두 가능. const student&는 읽기만 함
    friend std::ostream& operator<<(std::ostream& os, const student& s) {
        s.print(os); // virtual이므로 자식 객체면 자식 print가 실행됨
        return os;
    }

    // getter는 값을 조회하고 setter는 값을 변경함
    const std::string& getName() const { return name; }
    int getId() const { return id; }
    int getScore() const { return score; }
    char getGrade() const { return grade; }

    // a += 5 : 자기 자신을 수정 후 *this(자기 객체)를 참조로 반환
    student& operator+=(int s) {
        score += s;
        if (score > 100) score = 100;
        calGrade();
        return *this;
    }

    // 전위 ++a : 증가한 자기 자신 반환
    student& operator++() {
        if (score < 100) ++score;
        calGrade();
        return *this;
    }

    // 후위 a++ : int는 후위 구별용, 증가 전 복사본 반환
    student operator++(int) {
        student temp(*this);
        ++(*this);
        return temp;
    }

    // a == b : 학번 비교
    friend bool operator==(const student& s1, const student& s2) {
        return s1.id == s2.id;
    }

    // a + b : 두 학생의 점수 합산
    friend int operator+(const student& s1, const student& s2) {
        return s1.score + s2.score;
    }
};

} // namespace
