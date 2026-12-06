# Campaign checkpoint sequence validation

## Runtime contract

A campaign checkpoint stores the next beat identifier and the ordered list of completed campaign beat IDs for the same chapter. During restore, `AOWCampaignDirector::RestoreProgress` validates that data before changing any director state or broadcasting progression events.

For an in-progress chapter, the completed list must equal the exact prefix of that chapter's beat list preceding the saved next beat. For a completed chapter, the saved next-beat marker must be `CHAPTER_XX_COMPLETE` and every beat in that chapter must appear in order.

Restore rejects:
- A completed-list length inconsistent with the next beat.
- A beat from another chapter.
- A missing earlier beat.
- An out-of-order beat.
- A duplicate beat.
- A completion marker without every chapter beat completed.

This validation is performed before `CurrentChapterNumber`, `CurrentBeatIndex`, completion flags, or the completed-beat list are mutated. A rejected restore therefore leaves the director's existing runtime progression untouched.

## Verification status

The GitHub Actions static validator checks that the runtime source contains the exact-prefix and duplicate/order rejection guards. This is source inspection, not an Unreal runtime test. The new C++ must still be compiled and exercised in Unreal Engine 5.4 with valid, invalid, mid-chapter, and completed-chapter save fixtures.
