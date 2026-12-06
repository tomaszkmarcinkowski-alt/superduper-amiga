#!/bin/sh
set -eu
base=$(cd "$(dirname "$0")/.." && pwd)
temp=$(mktemp -d)
trap 'rm -rf "$temp"' EXIT
cd "$temp"
sed '/^#include "SD.h"$/d' "$base/SD3/adffile.c" > adapter.inc
cc -std=c89 -pedantic -Wall -Wextra -Werror -I. -I"$base/SD3" "$base/host/test_file.c" "$base/SD3/adf.c" -o adapter
./adapter
sed '/^#include "SD.h"$/d' "$base/SD3/adftransfer.c" > transfer.inc
cc -std=c89 -pedantic -Wall -Wextra -Werror -I. -I"$base/SD3" "$base/host/test_transfer.c" -o transfer
./transfer
sed -n '/^static int ADFMediaReady(/,/^static const struct AdfDiskHooks ADFHooks=/p' "$base/SD3/SD.c" | sed '$d' > raw_drive.inc
cc -std=c89 -pedantic -Wall -Wextra -Werror -I. -I"$base/SD3" "$base/host/test_raw_drive.c" -o raw_drive
./raw_drive
cc -std=c89 -pedantic -Wall -Wextra -Werror -I"$base/SD3" "$base/test_adf.c" "$base/SD3/adf.c" -o format
./format
sed -n '/^void ASLInit(/,/^static struct TagItem /p' "$base/SD3/ASL.c" | sed '$d' > ui.inc
sed -n '/^static unsigned char ChoosePath(/,$p' "$base/SD3/ASL.c" >> ui.inc
sed -n '/^void StepOption(/,/^}/p' "$base/SD3/Window.c" >> ui.inc
cc -std=c89 -Wall -Wextra -Werror -Wno-pointer-sign -I. "$base/host/test_ui.c" -o ui
./ui
{
    printf '#include <assert.h>\n'
    sed -n '/^enum Gadgets /,/};/p; /^#define STEP_FIRST /p; /^#define STEP_END /p; /^enum OptionGadgets /p; /^enum Windows[[:space:]]/p' "$base/SD3/SD.h"
    sed -n '/^char GadgetKey\[\]/p; /^short Op2Gadget(/,/^}/p' "$base/SD3/Window.c"
    cat <<'TEST'
int main(void) {
    assert(Op2Gadget('F', WIN_OPTIONS) == -1);
    assert(Op2Gadget('E', WIN_OPTIONS) == PRINTERRORS);
    assert(Op2Gadget('C', WIN_OPTIONS) == INCNAME);
    assert(Op2Gadget('F', WIN_MAIN) == FORMAT);
    assert(Op2Gadget('C', WIN_MAIN) == COPY);
    assert(Op2Gadget('V', WIN_OPTIONS) == VERIFY);
    return 0;
}
TEST
} > keys.c
cc -std=c89 -Wall -Wextra -Werror -Wno-sign-compare keys.c -o keys
./keys
{
    cat <<'TEST'
#include <assert.h>
#include <string.h>
#define max(a,b) ((a)>(b)?(a):(b))
#define CHECKBOX_WIDTH 26
enum { WIN_MAIN };
struct Window { int BorderLeft, BorderTop, BorderRight, BorderBottom, Width, Height; void *RPort; };
struct TextAttr { int ta_YSize; };
static struct TextAttr screenFont;
struct Screen { int WBorLeft, WBorTop, WBorRight, WBorBottom; struct TextAttr *Font; };
static struct Window mainWindow;
static struct Window *Window[] = { &mainWindow };
static struct Screen s = { 4, 2, 4, 2, &screenFont }, *Screen = &s;
static int XSize,YSize;
static int TextLength(void *rp,const char *label,int count) {
    (void)rp;(void)label;return count*XSize;
}
TEST
    sed -n '/^enum Gadgets /,/};/p' "$base/SD3/SD.h"
    sed -n '/^static char EnableADFText/p; /^static char \*GadgetText\[\]/,/};/p; /^struct OptLayout {/,/^static void UpdateWindow(/p' "$base/SD3/Window.c" | sed '$d'
    cat <<'TEST'
static void check_layout(int x,int y,struct OptLayout *initial) {
    struct OptLayout opened;
    struct Window win = { 4, 0, 4, 2, 0, 0, 0 };
    XSize=x;YSize=y;screenFont.ta_YSize=y;
    option_layout(initial,0);
    win.Width=initial->minW;
    win.Height=initial->minH;
    win.BorderTop=s.WBorTop+y+1;
    option_layout(&opened,&win);
    assert(opened.x+opened.panelLeft+opened.gap+opened.panelRight < win.Width);
    assert(opened.virtualY+opened.virtH < win.Height);
    assert(opened.field >= y && opened.row > opened.field);
}
int main(void) {
    struct OptLayout small,large;
    assert(DriveLabelX(400,444,24)==410);
    assert(DriveLabelX(400,444,19)==412);
    assert(DriveLabelX(441,495,22)==457);
    check_layout(8,8,&small);
    check_layout(10,12,&large);
    assert(large.minW > small.minW && large.minH > small.minH);
    assert(large.checkText[0] > small.checkText[0] && large.field > small.field);
    return 0;
}
TEST
} > layout.c
cc -std=c89 -Wall -Wextra -Werror layout.c -o layout
./layout
{
    cat <<'TEST'
#include <assert.h>
static int Copying, Dest, Source=-1, ADFMode, click;
#define DF0S 0
#define MASK(i) (1UL<<(i))
static int CheckClick(void) { return click; }
TEST
    sed -n '/^static int HasADFEndpoints(/,/^}/p; /^static unsigned long ADFDriveChoices(/,/^}/p' "$base/SD3/SD.c"
    sed -n '/^static int WantsDiskClick(/,/^}/p' "$base/SD3/SD.c"
    cat <<'TEST'
int main(void) {
    assert(!HasADFEndpoints() && ADFDriveChoices()==255);
    Source=3;assert(HasADFEndpoints() && ADFDriveChoices()==8);
    Source=-1;Dest=6;assert(HasADFEndpoints() && ADFDriveChoices()==240);
    Dest=0;click=1;
    assert(!WantsDiskClick());
    Source=0;
    assert(WantsDiskClick());
    ADFMode=1; Dest=8;
    assert(!WantsDiskClick());
    ADFMode=0; Copying=1;
    assert(!WantsDiskClick());
    Copying=0; click=0;
    assert(!WantsDiskClick());
    click=1; Source=-1;
    assert(WantsDiskClick());
    return 0;
}
TEST
} > clickloop.c
cc -std=c89 -Wall -Wextra -Werror clickloop.c -o clickloop
./clickloop
