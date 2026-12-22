$ErrorActionPreference = 'Stop'

$targets = @(
    @{
        Name = 'text1.exe'
        Compiler = 'clang++'
        Arguments = @('-std=c++17', '-Wall', '-I', 'include', 'src/text/text1/text1.cpp', 'include/List.cpp')
    },
    @{
        Name = 'text2_1.exe'
        Compiler = 'clang'
        Arguments = @('-std=c11', '-Wall', '-I', 'include', 'src/text/text2/text2_1.c', 'include/CharStack.c')
    },
    @{
        Name = 'text2_2.exe'
        Compiler = 'clang'
        Arguments = @('-std=c11', '-Wall', '-I', 'include', 'src/text/text2/text2_2.c', 'include/CharStack.c', 'include/FloatStack.c')
    },
    @{
        Name = 'text3.exe'
        Compiler = 'clang++'
        Arguments = @('-std=c++17', '-Wall', '-I', 'include', 'src/text/text3/text3.cpp', 'include/Queue.cpp')
    },
    @{
        Name = 'text3_Stack.exe'
        Compiler = 'clang++'
        Arguments = @('-std=c++17', '-Wall', '-I', 'include', 'src/text/text3/text3_Stack.cpp', 'include/Stack.cpp')
    },
    @{
        Name = 'text4.exe'
        Compiler = 'clang++'
        Arguments = @('-std=c++17', '-Wall', '-I', 'include', 'src/text/text4/text4.cpp')
    },
    @{
        Name = 'text5.exe'
        Compiler = 'clang++'
        Arguments = @('-std=c++17', '-Wall', '-I', 'include', 'src/text/text5/text5.cpp', 'include/BitTree.cpp')
    },
    @{
        Name = 'text6.exe'
        Compiler = 'clang'
        Arguments = @('-std=c11', '-Wall', '-I', 'include', 'src/text/text6/text6.c')
    },
    @{
        Name = 'text7.exe'
        Compiler = 'clang'
        Arguments = @('-std=c11', '-Wall', '-I', 'include', 'src/text/text7/text7.c')
    }
)

$buildDirectory = Join-Path $PSScriptRoot 'build\text'
New-Item -ItemType Directory -Force -Path $buildDirectory | Out-Null

Push-Location $PSScriptRoot
try {
    foreach ($target in $targets) {
        $compiler = Get-Command $target.Compiler -ErrorAction Stop
        $outputPath = Join-Path $buildDirectory $target.Name
        $arguments = @($target.Arguments) + @('-o', $outputPath)

        Write-Host "Building $($target.Name)..."
        & $compiler.Source @arguments
        if ($LASTEXITCODE -ne 0) {
            throw "Build failed for $($target.Name) with exit code $LASTEXITCODE."
        }
    }
} finally {
    Pop-Location
}

Write-Host "Build complete. Executables are in $buildDirectory"
