// macOS front end. Reuses src/engine, src/jsnum and src/ui/controller unchanged.
#import <Cocoa/Cocoa.h>
#include <algorithm>
#include <cwchar>
#include "../src/ui/controller.h"
#ifdef LAYOUT_2027
#include "../src/ui/help_gen_2027.h"
#else
#include "../src/ui/help_gen.h"
#endif
#ifdef LAYOUT_2027
#include "../src/ui/skin_gen_2027.h"
#else
#include "../src/ui/skin_gen.h"
#endif

static NSColor* rgb(unsigned c, CGFloat a = 1) {
    return [NSColor colorWithSRGBRed:(c >> 16 & 255) / 255.0 green:(c >> 8 & 255) / 255.0 blue:(c & 255) / 255.0 alpha:a];
}
static void fill(float x, float y, float w, float h, unsigned c, float r = 0) {
    [rgb(c) setFill];
    [[NSBezierPath bezierPathWithRoundedRect:NSMakeRect(x, y, w, h) xRadius:r yRadius:r] fill];
}
static void text(NSString* s, float x, float y, float size, bool bold, unsigned c, CGFloat a = 1) {
    NSFont* f = [NSFont fontWithName:bold ? @"Arial-BoldMT" : @"ArialMT" size:size];
    [s drawAtPoint:NSMakePoint(x, y) withAttributes:@{NSFontAttributeName: f, NSForegroundColorAttributeName: rgb(c, a)}];
}
static NSString* toNSString(const wchar_t* s) {
    return [[NSString alloc] initWithBytes:s length:wcslen(s) * sizeof(wchar_t) encoding:NSUTF32LittleEndianStringEncoding];
}
static double nowMs() { return NSProcessInfo.processInfo.systemUptime * 1000; }

@interface CalcView : NSView { Controller c; NSImage* skin[SKIN_PARTS]; }
@end

@implementation CalcView
- (instancetype)initWithFrame:(NSRect)r {
    if (!(self = [super initWithFrame:r])) return nil;
    for (int n = 0; n < SKIN_PARTS; ++n) {  // 2x captures, sharp on Retina
        const SkinData& d = SKINS[SKIN_COUNT - 1][n];
        NSBitmapImageRep* rep = [NSBitmapImageRep imageRepWithData:[NSData dataWithBytes:d.data length:d.size]];
        skin[n] = [[NSImage alloc] initWithSize:NSMakeSize(rep.pixelsWide / 2.0, rep.pixelsHigh / 2.0)];
        [skin[n] addRepresentation:rep];
    }
    NSUserDefaults* u = NSUserDefaults.standardUserDefaults;
    c.onTop = [u boolForKey:@"onTop"];
    c.opacityOn = [u boolForKey:@"opacityOn"];
    for (int i = 0; i < 2; ++i) {
        NSInteger v = [u integerForKey:i ? @"widget" : @"calc"];
        if (v >= MIN_OPACITY && v <= 100) c.opacity[i] = (int)v;
    }
    [self addTrackingArea:[[NSTrackingArea alloc] initWithRect:NSZeroRect
        options:NSTrackingMouseMoved | NSTrackingMouseEnteredAndExited | NSTrackingActiveAlways | NSTrackingInVisibleRect
        owner:self userInfo:nil]];
    return self;
}
- (BOOL)isFlipped { return YES; }
- (BOOL)acceptsFirstMouse:(NSEvent*)e { return YES; }

// Draws the captured image, clipped to region. (ox, oy) is the image's top-left corner.
- (void)blit:(int)part region:(Rc)r x:(float)ox y:(float)oy {
    [NSGraphicsContext saveGraphicsState];
    NSRectClip(NSMakeRect(r.x, r.y, r.w, r.h));
    NSSize s = skin[part].size;
    [skin[part] drawInRect:NSMakeRect(ox, oy, s.width, s.height) fromRect:NSZeroRect
                 operation:NSCompositingOperationSourceOver fraction:1 respectFlipped:YES hints:nil];
    [NSGraphicsContext restoreGraphicsState];
}
- (void)toggle:(bool)on x:(float)x y:(float)y {
    fill(x + 368, y, 36, 18, on ? 0x2ecc71 : 0x999999, 9);
    fill(x + (on ? 388 : 370), y + 2, 14, 14, 0xffffff, 7);
}
- (void)drawHelp {
    [NSGraphicsContext saveGraphicsState];
    NSRectClip(NSMakeRect(R_HELPVIEW.x, R_HELPVIEW.y, R_HELPVIEW.w, R_HELPVIEW.h));
    float sy = R_SWITCH.y - c.scroll, by = R_OPACITY.y - c.scroll;
    fill(R_SWITCH.x, sy, R_SWITCH.w, R_SWITCH.h, 0xf1f1f1, 4);
    text(@"Always on top", R_SWITCH.x + 11, sy + 8, 12, true, 0);
    [self toggle:c.onTop x:R_SWITCH.x y:sy + 7];
    fill(R_OPACITY.x, by, R_OPACITY.w, 94, 0xf1f1f1, 4);
    text(@"Adjust opacity", R_OPACITY.x + 11, by + 8, 12, true, 0);
    [self toggle:c.opacityOn x:R_OPACITY.x y:by + 7];
    for (int i = 0; i < 2; ++i) {
        Rc r = R_SLIDERS[i];
        float mid = r.y + r.h / 2 - c.scroll, done = r.w * (c.opacity[i] - MIN_OPACITY) / (100 - MIN_OPACITY);
        unsigned blue = c.opacityOn ? 0x4286f3 : 0xaaaaaa;
        text(i ? @"Widget" : @"Calculator", R_OPACITY.x + 11, mid - 8, 12, false, 0);
        text([NSString stringWithFormat:@"%d%%", c.opacity[i]], r.x + r.w + 10, mid - 8, 12, false, 0);
        fill(r.x, mid - 2, r.w, 4, 0xcccccc, 2);
        fill(r.x, mid - 2, done, 4, blue, 2);
        fill(r.x + done - 7, mid - 7, 14, 14, blue, 7);
    }
    float ox = R_HELPVIEW.x, ty = R_HELPVIEW.y - c.scroll + SWITCH_SPACE;
    for (const HelpLine& l : HELP_LINES) {
        float x = ox + 10 + (l.x - 10) * HELP_FONT, y = ty + l.y * HELP_GAP;
        text(toNSString(l.text), x, y, l.size * HELP_FONT, l.bold, l.color);
        if (l.underline) fill(x, y + l.h - 2, l.w * HELP_FONT, 1, l.color);
    }
    for (const Bullet& b : HELP_BULLETS) fill(ox + 10 + (b.x - 10) * HELP_FONT - 2.5f, ty + (b.y - 7) * HELP_GAP + 4.5f, 5, 5, 0, 2.5f);
    text(@"Original calculator design: TCS iON.", ox + 10, ty + 722 * HELP_GAP, 10, false, 0x555555);
    text(@"App icon: Calculator icons created by Icon Place - Flaticon.", ox + 10, ty + 722 * HELP_GAP + 16, 10, false, 0x555555);
    [NSGraphicsContext restoreGraphicsState];
    Rc t = c.thumbRect();
    fill(R_SCROLL.x, R_SCROLL.y, R_SCROLL.w, R_SCROLL.h, 0xcccccc, 4);
    fill(t.x, t.y, t.w, t.h, 0x999999, 4);
}
- (void)drawRect:(NSRect)dirty {
    Rc all{0, 0, c.width(), c.height()};
    [[NSBezierPath bezierPathWithRoundedRect:NSMakeRect(0, 0, all.w, all.h) xRadius:5 yRadius:5] addClip];  // as on Windows
    if (c.mini) { [self blit:SKIN_MINI region:all x:0 y:0]; return; }
    [self blit:c.help ? SKIN_HELP : SKIN_MAIN region:all x:0 y:0];
    if (c.hover.part == Part::Help) [self blit:c.help ? SKIN_HELPHOVER : SKIN_HOVER region:R_HELP x:0 y:0];
    if (c.help) { [self drawHelp]; return; }
    if (c.hover.part == Part::Key && c.pressed.part != Part::Key) [self blit:SKIN_HOVER region:BOXES[c.hover.index].r x:0 y:0];
    if (c.pressed.part == Part::Key) [self blit:SKIN_PRESS region:BOXES[c.pressed.index].r x:0 y:0];
    if (!c.degrees) [self blit:SKIN_RAD region:{SKIN_RAD_X, SKIN_RAD_Y, SKIN_RAD_W, SKIN_RAD_H} x:SKIN_RAD_X y:SKIN_RAD_Y];
    for (const Box& b : BOXES) {
        std::string id = b.id;
        const std::string* v = id == "keyPad_UserInput" ? &c.engine.entry()
                             : id == "keyPad_UserInput1" ? &c.engine.expression() : nullptr;
        if (!v) continue;
        NSString* s = @(v->c_str());
        float w = [s sizeWithAttributes:@{NSFontAttributeName: [NSFont fontWithName:@"ArialMT" size:DISPLAY_TEXT]}].width;
        [NSGraphicsContext saveGraphicsState];
        NSRectClip(NSMakeRect(b.r.x + 1, b.r.y + 1, b.r.w - 2, b.r.h - 4));
        text(s, b.r.x + b.r.w - 6 - w, b.r.y + (30 - DISPLAY_TEXT * 1.4f) / 2, DISPLAY_TEXT, false, 0);
        [NSGraphicsContext restoreGraphicsState];
    }
    float a = c.memoryAlpha(nowMs());
    if (a > 0) text(@"M", R_MEMORY.x, R_MEMORY.y, 13, false, 0, a);
    if (c.fading(nowMs())) [self performSelector:@selector(redraw) withObject:nil afterDelay:0.02];
}
- (void)redraw { self.needsDisplay = YES; }

// Applies size (top-left stays put), opacity and always-on-top.
- (void)apply {
    NSWindow* w = self.window;
    NSRect f = w.frame;
    [w setFrame:NSMakeRect(f.origin.x, NSMaxY(f) - c.height(), c.width(), c.height()) display:YES];
    w.alphaValue = c.activeOpacity() / 100.0;
    w.level = c.onTop ? NSFloatingWindowLevel : NSNormalWindowLevel;
    NSUserDefaults* u = NSUserDefaults.standardUserDefaults;
    [u setBool:c.onTop forKey:@"onTop"];
    [u setBool:c.opacityOn forKey:@"opacityOn"];
    [u setInteger:c.opacity[0] forKey:@"calc"];
    [u setInteger:c.opacity[1] forKey:@"widget"];
    [self redraw];
    [w invalidateShadow];  // the shadow follows the shape and size
}
- (NSPoint)at:(NSEvent*)e { return [self convertPoint:e.locationInWindow fromView:nil]; }
- (void)mouseMoved:(NSEvent*)e { NSPoint p = [self at:e]; c.move(p.x, p.y); [self redraw]; }
- (void)mouseExited:(NSEvent*)e { c.leave(); [self redraw]; }
- (void)mouseDragged:(NSEvent*)e { [self mouseMoved:e]; if (c.pressed.part == Part::Slider) [self apply]; }
- (void)mouseDown:(NSEvent*)e {
    NSPoint p = [self at:e];
    Part part = c.hit(p.x, p.y).part;
    if (part == Part::Header || (c.mini && part == Part::None)) { [self.window performWindowDragWithEvent:e]; return; }
    c.down(p.x, p.y);
    [self redraw];
}
- (void)mouseUp:(NSEvent*)e {
    NSPoint p = [self at:e];
    if (c.up(p.x, p.y) == Action::Close) [NSApp terminate:nil];
    else [self apply];
}
- (void)scrollWheel:(NSEvent*)e {
    c.wheel(e.hasPreciseScrollingDeltas ? e.scrollingDeltaY / 40 : e.scrollingDeltaY);
    [self redraw];
}
@end

@interface CalcWindow : NSWindow
@end
@implementation CalcWindow
- (BOOL)canBecomeKeyWindow { return YES; }  // borderless windows refuse by default
@end

int main() {
    @autoreleasepool {
        NSApplication* app = NSApplication.sharedApplication;
        app.activationPolicy = NSApplicationActivationPolicyRegular;
        NSRect r = NSMakeRect(0, 0, PANEL_W, PANEL_H);
        CalcWindow* w = [[CalcWindow alloc] initWithContentRect:r styleMask:NSWindowStyleMaskBorderless
                                                        backing:NSBackingStoreBuffered defer:NO];
        CalcView* v = [[CalcView alloc] initWithFrame:r];
        w.contentView = v;
        w.opaque = NO;  // lets the clipped corners show what is behind
        w.backgroundColor = NSColor.clearColor;
        [w center];
        [v apply];
        [w makeKeyAndOrderFront:nil];
        [app activateIgnoringOtherApps:YES];
        [app run];
    }
}
