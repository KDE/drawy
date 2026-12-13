<!--
SPDX-FileCopyrightText: 2025 None

SPDX-License-Identifier: CC-BY-SA-4.0
-->

# Contributing to Drawy
Thank you for taking the time to contribute. All contributions are valued, and we welcome ideas, fixes, improvements, and discussions. This guide explains how to participate effectively and respectfully.

If you enjoy the project but cannot contribute code, you can still support it:

* Star the repository
* Share it with others
* Mention it in related projects or discussions

## Table of Contents
* [I Want To Contribute](#i-want-to-contribute)
* [Reporting Bugs](#reporting-bugs)
* [Suggesting Enhancements](#suggesting-enhancements)
* [Your First Code Contribution](#your-first-code-contribution)
* [Improving the Documentation](#improving-the-documentation)
* [Merge Requests](#merge-requests)
* [AI Contributions](#ai-contributions)
* [Style Guidelines](#style-guidelines)
* [Commit Messages](#commit-messages)
* [Attribution](#attribution)

## I Want To Contribute
When contributing, ensure that all submitted work is your own and can be distributed under the project license.
If you want to discuss ideas or ask questions, join the Drawy Matrix room at [https://go.kde.org/matrix/#/#drawy:kde.org](https://go.kde.org/matrix/#/#drawy:kde.org).

## Reporting Bugs
Before filing a bug report:

* Confirm the issue occurs on the latest version
* Search existing issues
* Collect details such as OS, compiler version, steps to reproduce, and any relevant output

To report a bug:

* File a report on [KDE Bugzilla](https://bugs.kde.org/enter_bug.cgi?product=drawy)
* Describe what you expected to happen and what actually happened
* Provide reproducible steps and all collected information

The team will review the report, attempt reproduction, and label it appropriately.

## Suggesting Enhancements
Before proposing an enhancement:

* Confirm it does not already exist
* Ensure it aligns with the project scope

To suggest an enhancement:

* Open a wish on [KDE Bugzilla](https://bugs.kde.org/enter_bug.cgi?product=drawy) with a clear title
* Explain the motivation, expected behavior, and current limitations
* Include examples or screenshots if relevant

## Your First Code Contribution
If you are new to contributing:

* Check open bugs on [KDE Bugzilla](https://bugs.kde.org/buglist.cgi?product=drawy)
* Ask questions if anything is unclear

## Improving the Documentation
Documentation improvements are welcome. Update or extend documentation when you modify behavior or add new features.

## Merge Requests
* Open an issue before starting a merge request.
* Discuss the proposed solution in detail.
* Only begin work once the approach is approved.
* Ensure the project builds without warnings.
* Add tests where appropriate.

## AI Contributions
* You must say in your merge request if you used AI. If you do not, it will be closed without comment.
* Use your own words when talking to us or writing merge request descriptions. Any message written by AI will be ignored.
* Only submit AI-written code if you know exactly how it works. Even then, AI contributions are strongly discouraged because this project is 100% human-written. We know AI can help you write code faster and be more productive, but we care deeply about keeping this project written by real people, with the heart and thought only humans put into their code.

## Style Guidelines
### C++ Code
* Format all C++ code with `clang-format` before submitting (you can use the repository's `pre-commit` hooks; see [README-pre-commit.md](README-pre-commit.md)).
* Always use brace initialization such as `int a{5}`.
* Use smart pointers instead of raw pointers.
* Write clear and descriptive variable names.
* Add comments that help explain the intent behind code.
* Do not use [magic numbers](https://stackoverflow.com/a/47902).

### Licensing
* New source files must include REUSE-compliant license headers at the top.

## Commit Messages
Use the Conventional Commits standard.
See [https://www.conventionalcommits.org](https://www.conventionalcommits.org)

## Attribution
This guide takes inspiration from [contributing.md](https://contributing.md).
