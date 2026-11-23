#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct {
    int id;
    char title[100];
    char author[50];
    int available;
} Book;

Book books[MAX_BOOKS];
int bookCount = 0;

// 도서 등록
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("더 이상 도서를 등록할 수 없습니다.\n");
        return;
    }

    printf("\n[도서 등록]\n");

    books[bookCount].id = bookCount + 1;

    printf("도서명: ");
    scanf(" %99[^\n]", books[bookCount].title);

    printf("저자: ");
    scanf(" %49[^\n]", books[bookCount].author);

    books[bookCount].available = 1;

    bookCount++;

    printf("도서가 등록되었습니다.\n");
}

// 전체 도서 조회
void showBooks() {
    printf("\n[전체 도서 목록]\n");

    if (bookCount == 0) {
        printf("등록된 도서가 없습니다.\n");
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        printf("\n도서 번호: %d\n", books[i].id);
        printf("도서명: %s\n", books[i].title);
        printf("저자: %s\n", books[i].author);
        printf("대출 상태: %s\n",
            books[i].available ? "대출 가능" : "대출 중");
    }
}

// 도서 검색
void searchBook() {
    char search[100];
    int found = 0;

    printf("\n[도서 검색]\n");
    printf("검색할 도서명: ");
    scanf(" %99[^\n]", search);

    for (int i = 0; i < bookCount; i++) {
        if (strstr(books[i].title, search) != NULL) {
            printf("\n도서 번호: %d\n", books[i].id);
            printf("도서명: %s\n", books[i].title);
            printf("저자: %s\n", books[i].author);
            printf("대출 상태: %s\n",
                books[i].available ? "대출 가능" : "대출 중");

            found = 1;
        }
    }

    if (!found) {
        printf("검색 결과가 없습니다.\n");
    }
}

// 도서 정보 수정
void updateBook() {
    int id;

    printf("\n[도서 정보 수정]\n");
    printf("수정할 도서 번호: ");
    scanf("%d", &id);

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            printf("새로운 도서명: ");
            scanf(" %99[^\n]", books[i].title);

            printf("새로운 저자: ");
            scanf(" %49[^\n]", books[i].author);

            printf("도서 정보가 수정되었습니다.\n");
            return;
        }
    }

    printf("해당 도서를 찾을 수 없습니다.\n");
}

// 도서 삭제
void deleteBook() {
    int id;

    printf("\n[도서 삭제]\n");
    printf("삭제할 도서 번호: ");
    scanf("%d", &id);

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            for (int j = i; j < bookCount - 1; j++) {
                books[j] = books[j + 1];
            }

            bookCount--;

            printf("도서가 삭제되었습니다.\n");
            return;
        }
    }

    printf("해당 도서를 찾을 수 없습니다.\n");
}

// 도서 대출
void borrowBook() {
    int id;

    printf("\n[도서 대출]\n");
    printf("대출할 도서 번호: ");
    scanf("%d", &id);

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            if (books[i].available == 1) {
                books[i].available = 0;
                printf("도서 대출이 완료되었습니다.\n");
            } else {
                printf("이미 대출 중인 도서입니다.\n");
            }
            return;
        }
    }

    printf("해당 도서를 찾을 수 없습니다.\n");
}

// 도서 반납
void returnBook() {
    int id;

    printf("\n[도서 반납]\n");
    printf("반납할 도서 번호: ");
    scanf("%d", &id);

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            if (books[i].available == 0) {
                books[i].available = 1;
                printf("도서 반납이 완료되었습니다.\n");
            } else {
                printf("이미 반납된 도서입니다.\n");
            }
            return;
        }
    }

    printf("해당 도서를 찾을 수 없습니다.\n");
}

// 메인 함수
int main() {
    int menu;

    while (1) {
        printf("\n============================\n");
        printf("       도서 관리 프로그램\n");
        printf("============================\n");
        printf("1. 도서 등록\n");
        printf("2. 전체 도서 조회\n");
        printf("3. 도서 검색\n");
        printf("4. 도서 정보 수정\n");
        printf("5. 도서 삭제\n");
        printf("6. 도서 대출\n");
        printf("7. 도서 반납\n");
        printf("0. 프로그램 종료\n");
        printf("============================\n");
        printf("메뉴 선택: ");

        if (scanf("%d", &menu) != 1) {
            printf("잘못된 입력입니다.\n");
            return 1;
        }

        switch (menu) {
            case 1:
                addBook();
                break;

            case 2:
                showBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                updateBook();
                break;

            case 5:
                deleteBook();
                break;

            case 6:
                borrowBook();
                break;

            case 7:
                returnBook();
                break;

            case 0:
                printf("프로그램을 종료합니다.\n");
                return 0;

            default:
                printf("잘못된 메뉴입니다.\n");
        }
    }

    return 0;
}