@echo off
SET BUILD_DOCS=YES
SET WPI_DEBUG=YES
SET EMX=YES

REM This line is just for setting the compiler environment (PATH etc.).
REM Remove it or replace it with something which sets your environment.
call envicc

nmake


