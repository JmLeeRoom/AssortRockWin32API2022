// client.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "client.h"

#define MAX_LOADSTRING 100

// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다. // 2바이트 문자열 wcha_t WCHAR
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
// 함수 전방 선언 메인함수 에서 호출할껀데 구현은 아래쪽에 해놓음
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
int g_x = 0;
int g_y = 0;
// 진입점 함수
// 여러가지 인자 받아와서 실행
// 기본 설계 원칙이 있음
// _In_, _in_opt_ 등은 주석 언어
/*
라이브러리 헤더 파일에서 _In_z 및 _Out_z_cap_(_Size)와 같은 특수한 주석을 볼 수 있습니다. 
이러한 주석은 MICROSOFT SAL(소스 코드 주석 언어)의 예입니다. 
SAL은 함수가 해당 매개 변수 및 반환 형식을 사용하는 방법을 설명하는 주석 집합을 제공합니다. 
예를 들어, 가정과 마무리에 대한 보장을 나타냅니다. 
헤더 파일 <sal.h> 는 주석을 정의합니다.
*/
int APIENTRY wWinMain(_In_ HINSTANCE hInstance, // 실행된 프로세스의 시작 주소
                     _In_opt_ HINSTANCE hPrevInstance, // opt : 아무 의미없는 인자
                     _In_ LPWSTR    lpCmdLine, // 문자열 주소 넣어줌 wchar_t pointer
                     _In_ int       nCmdShow)
{

    // 사용자에게 보여주는 주소는 메모리를 가상으로 잡아줌
    // 딱히 의미없는 코드이다라는 것을 알려줌
    /*
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    */

    // TODO: 여기에 코드를 입력합니다.

    // 전역 문자열을 초기화합니다.
    // 사실상 의미는 없음
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_CLIENT, szWindowClass, MAX_LOADSTRING);

    // 윈도우 정보 등록
    // 윈도우가 어떤 정보를 띄울 것인지 관련 정보 세팅
    // 정보대로 윈도우 생성
    MyRegisterClass(hInstance);

    // 애플리케이션 초기화를 수행합니다:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    // 단축키 테이블
    // 윈도우 관련 테이블 단축키를 사용하지 않으면 필요 없음
    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CLIENT));

    MSG msg;

    // 기본 메시지 루프입니다:
    // 메시지 종류를 채운다.
    //msg.message;
    //msg.lParam;
    // 이러한 정보들을 큐에서 꺼내서 채움
    // 메시지에는 핸들이 있어
    // 메시지가 발생한 윈도우가 있은것
    //msg.hwnd//핸들

    // GetMessage
    // 메시지 큐에서 메시지 확인할 때까지 대기
    // GetMessage가 리턴되었다는거는 메시지가 있었다는 의미
    //while (GetMessage(&msg, nullptr, 0,0))
    //{
    //    // GetMessage는 언제 false 반환
    //    // msg.message == WM_QUIT인 경우 false를 반환 -> 프로그램 종료
    //    // GetMessage 방식으로는 게임을 만들기 힘듬
    //    // 기본 구조를 수정하여 게임 만들기 적합한 상태로 수업 진행
    //    // 
    //    if (!TranslateAccelerator(msg.hwnd,hAccelTable,&msg))
    //    {
    //        TranslateMessage(&msg);
    //        DispatchMessage(&msg);
    //    }
    //}

    // 렌더링은 화면을 계속 다시 그리는 작업
    // PC 게임은 안정적으로 60프레임

    while (true)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (WM_QUIT == msg.message)
                break;

            if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {
            // 메세지가 발생하지 않는 대부분의 시간
            // Game Code 수행
            // 디자인 패턴 ( 설계 유형 )

        }
    }

    return (int) msg.wParam;
}



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    // 정보 세팅
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CLIENT));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_CLIENT);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);

    /*
    window =! 프로세스

    */
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
//   주석:
//
//        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
//        주 프로그램 창을 만든 다음 표시합니다.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW, // szTitle project이름을 받아서 세팅해줌 // id를 받음 핸들이라고 함
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow); // nCmdShow false 면 보이지 않는다.
   UpdateWindow(hWnd);

   return TRUE;
}

#include <vector>
using std::vector;

struct tObjInfo
{
    // 사각형을 움직임을 위한 전역변수
    POINT g_ptObjPos;
    POINT g_ptObjScale;
};


vector<tObjInfo> g_vecInfo;

// 좌상단 좌표
POINT g_ptLT;

// 우하단 좌표
POINT g_ptRB;

//
//  함수: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  용도: 주 창의 메시지를 처리합니다.
//
//  WM_COMMAND  - 애플리케이션 메뉴를 처리합니다.
//  WM_PAINT    - 주 창을 그립니다.
//  WM_DESTROY  - 종료 메시지를 게시하고 반환합니다.
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // 메뉴 선택을 구문 분석합니다:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT: //msdn 무효화 영역(invalidate)이 발생한 경우 
        {
        // switch case 내부에서
        // 별도의 변수를 만들고 싶으면 {} 가 필요함
        // 내부적으로 가지고 있는 메모리가 있어서 가려지고 있다고 무효화 영역이 발생하지 않음
            PAINTSTRUCT ps;
            // 전처리기가 구조체를 만들어줌
            /*struct __HDC
            {
                int a;
            }typedef HDC;*/
            // 왜 int를 제공할까
            // 커널 오브젝트를 만들어서 id를 받는 자료형
            // 커널 오브젝트 종류가 다름
            // hid를 하나의 자료형으로 통일하면 브러쉬인지 펜인지 등등 구별이 안됨
            // 자료형이 즉 자료의 형태를 구별함
            // 커널 오브젝트라는 형태로 id만 받아야 되기 때문에 id로 받으면 구별이 안됨
            // 따라서 형태에 맞게 자료형을 다 만든것
            // 실수의 여지가 줄어듬


            /*
            * 디바이스 컨텍스트 그래픽 개체 집합과 관련 특성 및 출력에 영향을 주는 그래픽 모드를 정의하는 구조입니다. 
            그래픽 개체에는 선 그리기용 펜, 그리기 및 채우기용 브러시, 화면의 일부를 복사하거나 스크롤하기 위한 비트맵, 사용 가능한 색 집합을 정의하기 위한 색상표, 클리핑 및 기타 작업 영역, 그리기 및 그리기 작업 경로가 포함됩니다.
            이 섹션의 나머지 부분은 다음 세 영역으로 나뉩니다.
            즉, 그리기 작업 수행, 필요한 Data 집합
            DC의 목적지는 hWnd
            DC의 펜은 기본펜 black
            DC의 브러쉬는 기본 브러쉬
            픽셀 한칸은 3바이트
            RGB 약 255*255*255

            
            */
            // Device Context 만들어서 ID를 반환

            HDC hdc = BeginPaint(hWnd, &ps); //Device Context(그리기) 

            //직접 펜과 브러쉬를 만들어서 DC에 지급
            // 사용 방법을 모를때는 https://learn.microsoft.com/ko-kr/windows/win32/api/wingdi/nf-wingdi-createpen 레퍼런스 사이트를 찾아봄

            HPEN hRedPen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
            
            // https://learn.microsoft.com/ko-kr/windows/win32/api/wingdi/nf-wingdi-getstockobject
            // https://learn.microsoft.com/ko-kr/windows/win32/api/wingdi/nf-wingdi-createsolidbrush 
            HBRUSH hBlueBrush = CreateSolidBrush(RGB(0, 0, 255));

            
            //#define RGB(r,g,b)          ((COLORREF)(((BYTE)(r)|((WORD)((BYTE)(g))<<8))|(((DWORD)(BYTE)(b))<<16)))
            // 메모리는 b g r로 되어 있다 

            // object선택 함수
            // 기본 검은색 펜을 버리고 RedPen 삽입
            //HGDIOBJ 형이 안맞음 캐스팅 필수
            // void 포인터로 받고 캐스팅으로 받아줌
            // malloc과 비슷함
            
            // 기본 펜과 브러쉬 ID 값을 받아 둠
            HPEN hDefaultPen = (HPEN)SelectObject(hdc, hRedPen); // 범용적인 함수
            HPEN hDefaultBrush = (HPEN)SelectObject(hdc, hBlueBrush); // 범용적인 함수
            
            /*HBRUSH hBrush;
            HBRUSH hBrushDefault = (HBRUSH)SelectObject(hdc, hBrush);*/
            
            // TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...
            // 윈도우 핸들
            // 
            // 
            // 
            // 
            // 윈도우 좌표 : 작업영역은 타이틀바, 메뉴바 밑부터 시작
            // - 윈도우 좌표 단위는 픽셀 단위
            // - 픽셀이란? 해상도랑 관련있음 픽셀 하나하나는 메모리
            // - 모여서 가록구성 세로 구성함
            // - 모니터 장치에 메모리에 저장된 것이 들어가서 화면을 구성함
            // HDC는 무엇인지?
            // 윈도우에 그림이 그려짐

            // 변경된 펜과 브러쉬로 사각형을 그림
            //Rectangle(hdc, 10,10, 110,110);
            // 윈도우 함수는 위에서 아래로
            Rectangle(hdc, 
                g_ptObjPos.x -g_ptObjScale.x/2, 
                g_ptObjPos.y - g_ptObjScale.y / 2, 
                g_ptObjPos.x + g_ptObjScale.x / 2, 
                g_ptObjPos.y + g_ptObjScale.y / 2);

            // DC의 펜을 원래 펜으로 되돌림
            SelectObject(hdc, hDefaultPen); // 범용적인 함수
            SelectObject(hdc, hDefaultBrush); // 범용적인 함수

            // 다쓴 Red펜 삭제 요청
            DeleteObject(hRedPen);// 커널 오브젝트 삭제 요청
            DeleteObject(hBlueBrush);// 커널 오브젝트 삭제 요청


            EndPaint(hWnd, &ps);
        }
        break;

    case WM_KEYDOWN:
    {
        switch (wParam)
        {
        case VK_UP:
            g_ptObjPos.y -= 10;
            InvalidateRect(hWnd, nullptr, true);
            break;
        case VK_DOWN:
            g_ptObjPos.y += 10;
            InvalidateRect(hWnd, nullptr, true);
            break;
        case VK_LEFT:
            g_ptObjPos.x -= 10;
            InvalidateRect(hWnd, nullptr, true);
            break;
        case VK_RIGHT:
            g_ptObjPos.x += 10;
            InvalidateRect(hWnd, nullptr, true);
            break;

        case 'W':
        {
            g_ptObjPos.y -= 10;
            InvalidateRect(hWnd, nullptr, true);
            int a = 0;
            break;

        }
        break;
        }
        // 메시지 큐에서 바로 동작하는게 아닌 1초 있다가 들어옴
        // 따라서 개선해야함
    }
    case WM_LBUTTONDOWN:
    {
        // 2바이트씩 나눠 담아도 마우스 좌표를 나타내기 충분함
        // |2byte|2byte|
        //#define LOWORD(l)           ((WORD)(((DWORD_PTR)(l)) & 0xffff))
        //#define HIWORD(l)           ((WORD)((((DWORD_PTR)(l)) >> 16) & 0xffff))
        g_ptLT.x= LOWORD(lParam); // 마우스 X좌표
        g_ptLT.y = HIWORD(lParam); // 마우스 Y좌표
    }
    break;
    case WM_MOUSEMOVE:
    {

    }
    break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam); // 윈도우에서 처리되는 메시지는 디폴트에서 실행됨
    }
    return 0;
}

// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
