FIMS - FILE INTEGRITY MONITORING SYSTEM

PROJECT PURPOSE

FIMS is a cybersecurity application developed using the C programming
language. It monitors files selected by the user and detects whether
they have been modified, deleted, or remain unchanged.

The application uses SHA-256 hashing to create a digital fingerprint for
each registered file. It saves the original fingerprint and compares it
with a newly generated fingerprint during later scans.

PROJECT WORKFLOW

STEP 1 - FILE REGISTRATION

The user selects a file to monitor. The program reads the file,
generates its original SHA-256 hash, and saves the file path and hash.
This saved information becomes the baseline used for future checks.

STEP 2 - FILE SCANNING

The program checks all registered files. It first checks whether each
file exists. If a file is available, the program reads it and generates
a new SHA-256 hash.

STEP 3 - INTEGRITY VERIFICATION

The program compares the newly generated hash with the original hash
saved during registration. If both hashes match, the file is unchanged.
If the hashes are different, the file content has been modified.

STEP 4 - MISSING FILE DETECTION

The program checks whether each registered file can still be found at
its saved location. If a file cannot be found, the program reports that
it is missing. This can happen if the file was deleted or moved.

STEP 5 - STATUS NOTIFICATION

After checking each file, the program displays its status:

UNMODIFIED - The file content matches the original saved fingerprint.

MODIFIED - The file content has changed since it was registered.

MISSING - The file cannot be found at its registered location.

INACCESSIBLE - The program found the file but could not read it.

TECHNOLOGIES USED

C Programming - Used to develop the main application and its
functionality.

GCC - Used to compile the C source code.

OpenSSL - Used to generate SHA-256 hashes.

File Handling - Used to save and retrieve registered file paths and
original hashes.

FINAL OUTCOME

The final application will be a Windows executable (.exe). Users will be
able to register important files, scan them later, and see whether each
file is unmodified, modified, missing, or inaccessible.

PROJECT SCOPE

The first version will focus on file registration, SHA-256 hashing,
integrity verification, missing-file detection, and simple status
notifications. Features such as automatic background monitoring,
detailed security logs, exportable reports, and a graphical dashboard
can be considered for future versions.

IMPORTANT NOTE

FIMS detects changes by comparing file hashes. It does not automatically
identify who changed a file or determine whether a change was malicious.
The saved baseline should also be protected against unauthorized
modification.
