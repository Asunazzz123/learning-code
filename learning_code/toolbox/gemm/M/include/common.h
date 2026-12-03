#ifndef COMMON_H
#define COMMON_H

#import <Foundation/Foundation.h>
#import <Metal/Metal.h>

static inline void metalCheck(NSString *operation, NSError *error) {
    if (error) {
        NSLog(@"%@ failed [%@ %ld] %@", operation, error.domain,
              (long)error.code, error.localizedDescription);
    }
}

#endif
