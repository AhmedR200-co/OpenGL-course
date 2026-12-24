# مشروع المقرر — GLUT على VS Code + MinGW (بديل طريقة الـ zip)

## ليه ما طبقنا طريقة الـ zip حرفيًا؟
ملف `glutdlls37beta.zip` وطريقته موجّهان لـ **Visual Studio 2019** وتتطلب:
- نسخ `glut32.dll` إلى `C:\Windows\System32` و`SysWOW64` ← يحتاج **صلاحيات مدير** (غير متوفرة عندك).
- نسخ `.lib/.h` إلى مجلدات VS2019 ← **Visual Studio غير مثبّت عندك أصلًا**.
- الحزمة نفسها **32-بت** ولا تتوافق مع MinGW 64-بت.

لذلك بنيتُ **المكافئ الصحيح** لجهازك: استخدمنا **freeglut (64-بت)** المثبّتة في `D:\msys64`، وجعلنا
`#include <glut.h>` يعمل بإضافة مجلد `GL` لمسار الـ include.

## الملفات
| الملف | الوصف |
|---|---|
| `ball.cpp` | لعبة الكرة (تفادي obstacles) |
| `revision.cpp` | مراجعة: مثلثات ومربعات متحركة + تبديل مشهد |
| `basketball.cpp` | Basketball Adventure (مشهدان: صالة + ملعب) |
| `ball.exe` / `revision.exe` / `basketball.exe` | نسخ مبنية **جاهزة للتشغيل بالنقر المزدوج** |

## التشغيل السريع
- **بدون VS Code:** افتح المجلد ودبل-كلك على أي `.exe`.
- **من VS Code:** افتح هذا المجلد ← افتح الملف ← `Ctrl+Shift+B` (بناء) ← `F5` (تنقيح) أو مهمة **GLUT: run**.

## أمر البناء المكافئ
```powershell
g++ -std=c++17 -O2 -static -I D:/msys64/ucrt64/include/GL -DFREEGLUT_STATIC ball.cpp -o ball.exe `
    -l:libfreeglut.a -lopengl32 -lglu32 -lgdi32 -luser32 -lwinmm
```
- `-I .../include/GL` ← يجعل `<glut.h>` يُوجد (بدون كتابة `GL/`).
- `-DFREEGLUT_STATIC` + `-static` ← لا حاجة لأي DLL وقت التشغيل.

## التحقق (أدلة فعلية)
- بناء `ball`/`revision`/`basketball`: `exit=0`، بلا أخطاء.
- تشغيل `ball.exe` في بيئة نظيفة (`PATH=System32`): النافذة فُتحت دون انهيار.

> ملاحظة: لو طلب منك المدرّس **نفس طريقة الـ zip بالضبط** (VS2019 + System32)، فهذه تحتاج جهاز فيه
> Visual Studio 2019 وحساب مدير — أخبرني وأجهّز لك خطواتها كاملة لبيئة مطابقة.
