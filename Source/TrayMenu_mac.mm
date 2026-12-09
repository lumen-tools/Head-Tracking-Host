// Head Tracking Host
// Copyright (C) 2026 lumen-tools and contributors
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// Mac: the menu bar icon's right-click menu as a normal macOS menu (see TrayMenu.h).

#include "TrayMenu.h"

#import <AppKit/AppKit.h>

#if __has_feature (objc_arc)
 #define HTH_RELEASE(x)
#else
 #define HTH_RELEASE(x) [x release]
#endif

@interface HTHTrayMenuTarget : NSObject
@property (nonatomic) NSInteger chosen;
- (void) choose:(NSMenuItem*)item;
@end

@implementation HTHTrayMenuTarget
- (void) choose:(NSMenuItem*)item { self.chosen = item.tag; }
@end

namespace traymenu
{
int show (void*, const std::vector<std::wstring>& items)
{
    @autoreleasepool
    {
        HTHTrayMenuTarget* target = [[HTHTrayMenuTarget alloc] init];
        NSMenu* menu = [[NSMenu alloc] initWithTitle:@""];
        menu.autoenablesItems = NO;
        for (size_t i = 0; i < items.size(); ++i)
        {
            NSString* title = [[NSString alloc] initWithBytes:items[i].data()
                                                       length:items[i].size() * sizeof (wchar_t)
                                                     encoding:NSUTF32LittleEndianStringEncoding];
            NSMenuItem* item = [[NSMenuItem alloc] initWithTitle:title action:@selector (choose:) keyEquivalent:@""];
            item.target = target;
            item.tag = (NSInteger) i + 1;
            item.enabled = YES;
            [menu addItem:item];
            HTH_RELEASE (item);
            HTH_RELEASE (title);
        }
        // At the mouse position, like the menus of other menu bar icons; returns when it is closed.
        [menu popUpMenuPositioningItem:nil atLocation:[NSEvent mouseLocation] inView:nil];
        const int chosen = (int) target.chosen;
        HTH_RELEASE (menu);
        HTH_RELEASE (target);
        return chosen;
    }
}

bool mouseButtonDown()
{
    return [NSEvent pressedMouseButtons] != 0;
}

void wakeEventLoop()
{
    NSEvent* event = [NSEvent otherEventWithType:NSEventTypeApplicationDefined location:NSZeroPoint modifierFlags:0
                                       timestamp:0 windowNumber:0 context:nil subtype:0 data1:0 data2:0];
    [NSApp postEvent:event atStart:YES];
}
}
