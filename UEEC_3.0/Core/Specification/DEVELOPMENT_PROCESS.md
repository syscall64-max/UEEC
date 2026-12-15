# UEEC 3.0 — Specification-first research and development

Owner-directed working method, 2026-12-15. Applies to every UEEC 3.0 experiment. The purpose is traceable agreement between design, implementation, tests and evidence.

## Stage lifecycle

1. **Discussion and scope.** Agree on the research question, format semantics, requirements, exclusions and unresolved decisions before implementation.
2. **Specification.** Create a stage-specific design document in the experiment directory, referencing the common format specification. Define invariants, expected behavior, compatibility implications, acceptance criteria and test plan. Record owner approval before implementing the stage.
3. **Implementation and test preparation.** Implement only the agreed scope and derive tests and expected outcomes from the approved document. Keep tests independent of implementation assumptions where practical. Trace each requirement to relevant tests and source components.
4. **Validation.** Run tests only on the owner's authorized Ubuntu infrastructure, never GitHub-hosted or other cloud test runners. Record exact commit, commands, environment, expected and observed results, failures, skips and limitations. Distinguish structural evidence from execution evidence; never invent results.
5. **Review and closure.** Compare specification, implementation and test evidence. Resolve deviations, document remaining limitations and obtain owner approval before advancing. Preserve the accepted checkpoint and its evidence.
6. **Next stage.** Create a new specification and acceptance plan before starting the next experiment. Do not silently expand the previous stage.

## Controlled changes during a stage

A specification is not immutable. New findings, errors or justified improvements can require revisions. Record the rationale, impacted requirements and compatibility consequences; agree on semantic changes with the owner. Update the specification, implementation, tests and expected outcomes together, preserving prior evidence and history. Repeat affected tests and regression checks on owner-local infrastructure. Do not change an expected result simply to make a failing implementation pass. A stage is not complete while its approved specification, implementation and tests disagree.

## Stage document checklist

- Objective, scope and exclusions.
- Format definitions and invariants; distinguish approved rules from open questions.
- Acceptance criteria and requirement-to-test coverage.
- Implementation references and compatibility impact.
- Reproducible test plan and observed evidence.
- Revision history, open issues and closure decision.

This document establishes process only. It does not approve the unresolved UEEC 3.0 wire decisions or authorize new runtime functionality. The current first-stage redesign must be finalized in a separate specification before its implementation. Existing design notes remain the discussion record.

## Incremental shared headers and identifiers

Maintain a single shared Core/Headers directory, extending existing definitions stage by stage without duplicated snapshots. Introduce only structures and identifiers required by current or completed experiments; defer speculative definitions. Update the approved stage specification, shared headers, implementation and tests together; retain previous states in Git and regression evidence. Do not silently change assigned identifiers. Design discussion and documentation can continue while the owner's local test environment is unavailable; implementation follows approval and tests remain owner-local.
