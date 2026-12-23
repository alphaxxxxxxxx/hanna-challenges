# Next steps

To make this workflow produce a real QMOD, the project must be migrated onto the
correct Quest mod template for Beat Saber 1.40.8. The template supplies the
loader entry point, ABI/toolchain settings, dependency declarations, and QMOD
packaging rules.

Do not rename a placeholder file to `.qmod`: MBF needs a valid package containing
a working ARM64 native library and correct metadata.
