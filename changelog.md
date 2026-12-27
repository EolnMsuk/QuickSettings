# QuickSettings Changelog

## 1.1.0

- Keep Settings available for confirmed apps while eligibility refreshes in the background.
- Preserve eligibility invalidation when preferences or installed apps change.

## 1.0.6

- Renamed the Home Screen shortcut to **Settings**.
- Removed the shortcut from Apple apps. Supported non-Apple apps work as before.

## 1.0.4

- Restored the 1.0.2 Settings-opening and eligibility flow after the reported 1.0.3 regression.
- Added a focused **Settings** fallback for Stocks and Voice Memos on iOS 15-17.
- Restored the 30-second discovery snapshot: cold or expired discovery may temporarily hide the action, and stale menu selections may cancel.

## 1.0.3

- Fixed missing **Settings** shortcuts for built-in apps, including Stocks and Voice Memos.
- Improved opening the correct app page in Settings.
- Made the QuickSettings banner easier to read and added space above the enable switch.
- Removed the repeated banner from the package details page.
- Added a simple guide to choosing the correct download.

## 1.0.2

- Fixed **Settings** appearing for apps without an app-specific Settings page.
- Preserved other Home Screen quick actions and their order.
- Improved handling of app changes and the enable/disable switch.

## 1.0.1

- Improved Settings opening and responsiveness.
- Added Settings shortcuts for more built-in apps.
- Made **Settings** available on all application icons.
- Improved handling of repeated taps and app changes.

## 1.0.0

- Initial release of QuickSettings.
- Added **Settings** for apps with a Settings page while keeping other quick actions intact.
- Added a live **Enable QuickSettings** switch.
- Included light and dark artwork, update checks, support links, and donation options.
- Added RootHide, rootless, and rootful packages for iOS 15.0 and later.
