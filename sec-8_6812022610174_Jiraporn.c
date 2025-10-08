#include <stdio.h>
#include <string.h>

// ฟังก์ชันคำนวณค่าปรับพื้นฐาน
float calculate_base_fine(int days[], char types[], int n) {
    float base = 0;
    for (int i = 0; i < n; i++) {
        if (types[i] == 'F' || types[i] == 'f')
            base += days[i] * 5;
        else if (types[i] == 'A' || types[i] == 'a')
            base += days[i] * 10;
        else if (types[i] == 'R' || types[i] == 'r')
            base += days[i] * 25;
    }
    return base;
}

// ฟังก์ชันคำนวณค่าปรับสุดท้าย
float calculate_final_fine(int days[], char types[], int n) {
    float base = calculate_base_fine(days, types, n);
    float total = base;
    int totalDays = 0;
    int hasR = 0;

    for (int i = 0; i < n; i++) {
        totalDays += days[i];
        if (types[i] == 'R' || types[i] == 'r') hasR = 1;

        if (types[i] == 'A' || types[i] == 'a')
            total += days[i] * 10 * 0.15; // เพิ่ม 15%
        else if (types[i] == 'F' || types[i] == 'f')
            total -= days[i] * 5 * 0.10; // ลด 10%
    }

    // ถ้าวันรวมเกิน 40 และมี R ให้เพิ่มอีก 5%
    if (totalDays > 40 && hasR) {
        total += base * 0.05;
    }

    return total;
}

int main() {
    int n;
    printf("จำนวนหนังสือที่คืนช้า (1-10): ");
    scanf("%d", &n);

    int days[n];
    char types[n];

    for (int i = 0; i < n; i++) {
        printf("\nหนังสือเล่มที่ %d\n", i + 1);
        printf("ประเภท (F=นิยาย, A=วิชาการ, R=วารสาร): ");
        scanf(" %c", &types[i]);
        printf("จำนวนวันล่าช้า: ");
        scanf("%d", &days[i]);
    }

    printf("\n--- รายงานค่าปรับ ---\n");
    for (int i = 0; i < n; i++) {
        printf("เล่มที่ %d: ประเภท %c ล่าช้า %d วัน\n", i + 1, types[i], days[i]);
    }

    float base = calculate_base_fine(days, types, n);
    float final = calculate_final_fine(days, types, n);

    printf("\nยอดค่าปรับพื้นฐาน (Base Fine): %.2f บาท\n", base);
    printf("ยอดค่าปรับสุดท้าย (Final Fine): %.2f บาท\n", final);

    return 0;
}