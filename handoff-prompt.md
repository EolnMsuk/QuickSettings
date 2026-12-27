# QuickSettings handoff prompt

Execute C:\QuickSettings\plan.md in the local QuickSettings project.

Read the plan and current source first. The observed issue is that a supported app sometimes needs a second long press before Settings appears. The suspected cause is clearing the eligibility snapshot when its 30-second freshness interval expires, before asynchronous discovery finishes.

Implement the plan to retain the last known snapshot during ordinary refresh. Preserve hard invalidation for preference changes and application model changes, reject outdated discovery results, and keep activation generation checks effective. Preserve cold-start behavior, existing eligibility rules, Apple-app exclusion, retry spacing, and the asynchronous menu path.

Limit changes to what the plan needs. Do not change release metadata, packaging, routing, or shortcut labels. Preserve unrelated user edits. Perform focused local verification and report what was checked, any limitations, and the device checks still needed. Do not claim runtime confirmation from source review alone.
