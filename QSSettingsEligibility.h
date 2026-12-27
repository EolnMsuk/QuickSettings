// QuickSettings — EolnMsuk. See LICENSE.
#pragma once
#import <Foundation/Foundation.h>

typedef NS_ENUM(NSUInteger, QSSettingsEligibilityState) {
    QSSettingsEligibilityUnknown,
    QSSettingsEligibilityIneligible,
    QSSettingsEligibilityEligible
};

@interface QSSettingsEligibility : NSObject
+ (instancetype)sharedEligibility;
// Older preference publications cannot re-enable discovery after a newer reload.
- (void)setEnabled:(BOOL)enabled preferenceGeneration:(NSUInteger)generation;
// Memory-only lookups; com.apple. targets are always ineligible without discovery.
// Aged snapshots remain usable during asynchronous refresh. On cold start,
// unconfirmed targets remain unknown. Generation is populated when supplied.
- (QSSettingsEligibilityState)stateForBundleIdentifier:(NSString *)bundleID
                                          generation:(NSUInteger *)generation;
- (BOOL)isEligibleBundleIdentifier:(NSString *)bundleID generation:(NSUInteger)generation;
@end
