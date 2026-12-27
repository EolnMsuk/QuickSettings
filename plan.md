# QuickSettings eligibility refresh plan

## Goal

Keep the Settings shortcut visible for a previously confirmed eligible app while its eligibility is being refreshed. Currently the 30-second freshness check clears the snapshot before asynchronous discovery completes, so the first long press can omit Settings. Preserve the existing discovery rules and asynchronous UI behavior.

This plan supersedes the earlier release plan in this file. It covers the cache behavior only. No version, packaging, documentation, routing, or shortcut-label changes are requested.

## 1. Establish the baseline

Read the current implementation in QSSettingsEligibility.m and .h, QSPaneResolver.m, and Tweak.x. Confirm the menu calls hasSettingsForBundleIdentifier: and the activation path validates eligibility and its generation. Preserve unrelated edits. Work locally.

## 2. Separate refresh from invalidation

In QSSettingsEligibility.m, distinguish an aged snapshot from an invalidated snapshot.

- Keep the existing snapshot and its generation when the 30-second freshness interval elapses. Return its known state immediately and request a background refresh if enabled.
- Keep cold-start behavior unknown until discovery supplies a result. Never block a menu lookup on discovery, preferences IPC, or native model calls.
- Keep hard invalidation for disabling/reloading preferences and application model changes. Increment the generation and clear the snapshot for these events, so removed apps and stale work cannot remain authorized. Retain the Apple-app exclusion and initialize the generation output on every path.
- Track freshness separately from snapshot availability. Ensure a stale snapshot triggers refresh even though _hasSnapshot remains YES. Retain refresh coalescing, serial discovery, and the five-second minimum attempt spacing.

## 3. Publish replacements safely

- Capture the generation before scheduling discovery and reject results if a hard invalidation or disable occurred while the work was pending.
- Publish a complete, reliable replacement atomically under the existing monitor. Update its timestamp only on accepted publication. Never clear the old snapshot merely because a refresh started or failed.
- An incomplete or failed result must not overwrite a previously complete snapshot or turn missing entries into definitive negatives. Retain the last known snapshot and use the existing bounded retry policy. On a cold start, preserve the current handling of explicitly known states from a partial result, without treating unknown entries as ineligible. Track whether a complete snapshot exists if needed.
- Allow later demand to retry after the bounded retries are exhausted, subject to the existing spacing. Avoid scheduling a new refresh on every lookup while one is pending.
- Ensure generation checks remain meaningful when a replacement changes eligibility. Advance the generation on accepted replacement when states change, so pending activations cannot use an obsolete positive. Avoid advancing it solely because a refresh started or returned identical states. Preserve the existing activation revalidation and cancellation paths.
- Account for the generation change caused by publication itself when clearing the pending flag and deciding whether to schedule another refresh. Do not mistake that change for an external invalidation and create a refresh loop.

## 4. Review and verify

Review synchronization and all generation transitions, including preference reloads racing with discovery, application-change notifications, and pending activations. Keep native calls outside the monitor. Update comments in QSSettingsEligibility.h to describe stale-result use and cold-start behavior.

Use focused local checks appropriate to the available toolchain. Exercise or trace these cases without adding a large test suite:

| Scenario | Expected result |
| --- | --- |
| Warm eligible app, before and after 30 seconds | Settings appears on the first long press; refresh occurs asynchronously after expiry. |
| Warm ineligible app | No Settings shortcut during refresh. |
| Refresh fails or is incomplete | Last complete result remains available; retries are bounded and later demand can retry. |
| Cold start | Unknown remains hidden until a result is available. |
| Complete refresh changes eligibility | New state replaces old state; pending requests with obsolete generations are cancelled. |
| Disable, preference reload, install or uninstall during refresh | Hard invalidation prevents old results from being published or used. |
| Rapid repeated long presses | No overlapping discovery; stock shortcut ordering and duplicate removal remain intact. |
| Apple app, folder, or bookmark | Existing exclusions remain intact. |

If local compilation is unavailable, state that explicitly. Device verification is still needed to establish actual SpringBoard menu behavior. Report changed files, checks performed, and remaining limitations. Do not claim device testing or package builds unless actually performed.
