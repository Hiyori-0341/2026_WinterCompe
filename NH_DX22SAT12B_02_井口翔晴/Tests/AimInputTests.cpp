#include "AimInput.h"
#include <cmath>
#include <cstdio>
#include <limits>
bool close(float a,float b) { return std::fabs(a-b)<0.01f; }
#define CHECK(x) do { if (!(x)) { std::printf("Failed at line %d\n",__LINE__); return 1; } } while(0)
int main()
{
    AimSample s; s.active=true; s.viewportSize={1280,720};
    s.mouseValid=true; s.mousePosition={300,300};
    AimCursor cursor;
    cursor.Update(s,1.0f/60);
    CHECK(cursor.GetInput().isValid && close(cursor.GetInput().position.x,300));
    s.rightStick={1,0}; cursor.Update(s,1.0f/60);
    CHECK(cursor.GetInput().device==AimDevice::Controller);
    CHECK(close(cursor.GetInput().position.x,315));
    s.rightStick={0,1}; cursor.Update(s,1.0f/60);
    CHECK(close(cursor.GetInput().position.y,285));
    s.rightStick={0,0}; cursor.Update(s,1.0f/60);
    CHECK(cursor.GetInput().device==AimDevice::Controller && close(cursor.GetInput().position.y,285));
    s.mousePosition={310,310}; cursor.Update(s,1.0f/60);
    CHECK(cursor.GetInput().device==AimDevice::Mouse && close(cursor.GetInput().position.y,310));
    s.active=false; cursor.Update(s,1.0f/60);
    CHECK(!cursor.GetInput().isValid);
    s.active=true; s.mouseValid=false; s.rightStick={1,1}; cursor.Update(s,10);
    CHECK(close(cursor.GetInput().position.x,1279) && close(cursor.GetInput().position.y,0));
    s.rightStick={0,0}; s.viewportSize={640,360}; cursor.Update(s,1);
    CHECK(cursor.GetInput().isValid && cursor.GetInput().position.x<640);
    s.viewportSize={0,0}; cursor.Update(s,1); CHECK(!cursor.GetInput().isValid);
    cursor.Reset(); CHECK(!cursor.GetInput().isValid);

    AimCursor a,b; a.SetSpeed(100); b.SetSpeed(100);
    s={}; s.active=true; s.viewportSize={1280,720}; s.rightStick={1,0};
    for(int i=0;i<60;++i) a.Update(s,1.0f/60);
    for(int i=0;i<120;++i) b.Update(s,1.0f/120);
    CHECK(close(a.GetInput().position.x,b.GetInput().position.x));
    CHECK(close(a.GetInput().position.x,740));
    AimCursor diagonal; diagonal.SetSpeed(100); s.rightStick={1,1};
    diagonal.Update(s,1);
    CHECK(close(diagonal.GetInput().position.x,640+100/std::sqrt(2.0f)));
    auto old=diagonal.GetInput().position;
    diagonal.Update(s,std::numeric_limits<float>::quiet_NaN());
    CHECK(close(old.x,diagonal.GetInput().position.x));
    std::puts("PASS: device arbitration, stick direction, hold, bounds, focus, resize, frame rate, diagonal speed.");
}
