#define Buff__SIZE 2050
int     Buff__bufInd;
char    Buff__bufArr[Buff__SIZE];

/* 於緩衝特定位置讀取一個字節 ------------------------*/
int Buff__getByte(int index)
{
    // 記錄於緩衝的第一和第二個字元應該是在 ['a'; 'p'] 的範圍，否則就不是影像的資料
    if ((Buff__bufArr[index    ] < 'a') || (Buff__bufArr[index    ] > 'p')) return -1;
    if ((Buff__bufArr[index + 1] < 'a') || (Buff__bufArr[index + 1] > 'p')) return -1;

    // 字元 'a' 意思是 0, 而字元 'p' 意思則是15,
    // 第一個字元描述了低位 4 位元, 而第二個為高位 4 位元 
    return ((int)Buff__bufArr[index] - 'a') + (((int)Buff__bufArr[index + 1] - 'a') << 4);
}

/* 於緩衝特定位置讀取一個字節 ------------------------*/
int Buff__getWord(int index)
{
    // 讀取字節的低位元組
    int a = Buff__getByte(index); 

    // 若不是影像資料，則退出
    if (a == -1) return -1;

    // Read high byte of the word
    int b = Buff__getByte(index + 2);

    // 若不是影像資料，則退出
    if (b == -1) return -1;

    // 回傳字節值
    return a + (b << 8);
}

/* 檢查緩衝區的資料結尾是否為特定字串 --------------------*/
int Buff__signature(int index, char*str)
{
    // 直到字串的結尾的字串字元
    while (*str != 0)
    {
        // 若相對應的字元不相同則回傳 false    
        if (Buff__bufArr[index++] != *str) return false;
        str++;
    }

    // 否則則回傳 true
    return true;
}
