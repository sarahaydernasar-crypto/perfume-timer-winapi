#include <windows.h>
#include <stdio.h>
#include "resource.h"

struct Perfume {
    char name[50];
    int year;
    char notes[100];
};

Perfume perfumes[5] = {
    {"Chanel No.5", 1921, "Aldehydes, Jasmine, Neroli"},
    {"Dior Sauvage", 2015, "Bergamot, Pepper, Ambroxan"},
    {"Black Orchid", 2006, "Truffle, Orchid, Patchouli"},
    {"Aventus", 2010, "Pineapple, Birch, Musk"},
    {"Bleu de Chanel", 2010, "Grapefruit, Lemon, Mint"}
};

int vpos = 0;
int timer_count = 0;

BOOL CALLBACK DialogProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nShow) {
    return DialogBox(hInst, MAKEINTRESOURCE(IDD_MYDB), NULL, (DLGPROC)DialogProc);
}

BOOL CALLBACK DialogProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) {
    static int selIndex = 0;
    char buffer[256];

    switch(msg) {
    case WM_INITDIALOG:
        for(int i=0; i<5; i++) 
            SendDlgItemMessage(hDlg, IDD_LB1, LB_ADDSTRING, 0, (LPARAM)perfumes[i].name);
        SetScrollRange(GetDlgItem(hDlg, ID_SB1), SB_CTL, 0, 60, TRUE);
        CheckRadioButton(hDlg, IDD_RB1, IDD_RB2, IDD_RB1);
        return TRUE;

    case WM_COMMAND:
        switch(LOWORD(wParam)) {
        case IDD_LB1:
            if(HIWORD(wParam) == LBN_SELCHANGE)
                selIndex = (int)SendDlgItemMessage(hDlg, IDD_LB1, LB_GETCURSEL, 0, 0);
            break;

        case IDD_NOTES:
            SetDlgItemText(hDlg, IDD_EB1, perfumes[selIndex].notes);
            break;

        case IDD_YEAR:
            sprintf(buffer, "Year: %d", perfumes[selIndex].year);
            SetDlgItemText(hDlg, IDD_EB1, buffer);
            break;

        case IDD_START:
            timer_count = vpos;
            SetTimer(hDlg, ID_TIMER1, 1000, NULL);
            if(IsDlgButtonChecked(hDlg, IDD_RB1)) ShowWindow(GetParent(hDlg), SW_MINIMIZE);
            break;

        case IDD_DELETE:
            if(selIndex >= 0) {
                SendDlgItemMessage(hDlg, IDD_LB1, LB_DELETESTRING, selIndex, 0);
                SetDlgItemText(hDlg, IDD_EB1, "");
                selIndex = 0;
                SendDlgItemMessage(hDlg, IDD_LB1, LB_SETCURSEL, 0, 0);
            }
            break;

        case IDCANCEL: 
            EndDialog(hDlg, 0); 
            break;
        }
        break;

    case WM_VSCROLL:
        if(LOWORD(wParam) == SB_THUMBTRACK || LOWORD(wParam) == SB_THUMBPOSITION) {
            vpos = HIWORD(wParam);
            SetScrollPos((HWND)lParam, SB_CTL, vpos, TRUE);
            sprintf(buffer, "Timer set to: %d seconds", vpos);
            SetDlgItemText(hDlg, IDD_EB1, buffer);
        }
        return TRUE;

    case WM_TIMER:
        if(timer_count > 0) {
            timer_count--;
            if(IsDlgButtonChecked(hDlg, IDD_CB1)) {
                sprintf(buffer, "Remaining: %d", timer_count);
                SetDlgItemText(hDlg, IDD_EB1, buffer);
            }
        } else {
            KillTimer(hDlg, ID_TIMER1);
            MessageBox(hDlg, "Time to apply your perfume!", "Timer Done", MB_OK | MB_ICONINFORMATION);
            ShowWindow(GetParent(hDlg), SW_RESTORE);
        }
        return TRUE;
    }
    return FALSE;
}