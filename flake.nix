{
  description = "Tenchu: Return from Darkness matching decompilation";
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { nixpkgs, ... }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
      python = pkgs.python3.withPackages (p: [ p.capstone ]);
      wibo = pkgs.fetchurl {
        url = "https://github.com/decompals/wibo/releases/download/1.2.0/wibo-x86_64";
        hash = "sha256-AY4OQgIyRSfs3VZwX2eFoEQQQVsTILZKVwllm0nyXfs=";
        executable = true;
      };
      compilers = pkgs.fetchurl {
        url = "https://github.com/dbalatoni13/compilers/releases/download/compilers_20261205/compilers_20261205.zip";
        sha256 = "a48a489de656b693913c917db20a247a1135325df1046ad8d591872d9436725f";
      };
      msvc = pkgs.runCommandLocal "msvc-13.10.3077" {
        nativeBuildInputs = [ pkgs.unzip ];
      } ''
        mkdir -p "$out/bin" "$out/lib"
        unzip -qj ${compilers} 'Win32/7.1/cl.exe' 'Win32/7.1/c1.dll' \
           'Win32/7.1/c1xx.dll' 'Win32/7.1/c2.dll' 'Win32/7.1/mspdb71.dll' -d "$out/lib"
        unzip -qj ${compilers} 'Win32/7.1/Include/*' -d "$out/lib/include"
        cat > "$out/bin/cl71" <<SCRIPT
        #!${pkgs.runtimeShell}
        exec ${wibo} "$out/lib/cl.exe" "\$@"
        SCRIPT
        chmod +x "$out/bin/cl71"
      '';
    in {
      devShells.${system}.default = pkgs.mkShellNoCC {
        # Host tests never link libraries from this shell's output. Adding
        # its rpath splits checkout names containing spaces into linker inputs.
        NIX_NO_SELF_RPATH = "1";
        packages = [ msvc pkgs.stdenv.cc python pkgs.ruff pkgs.git pkgs.ripgrep
          pkgs.gitleaks pkgs.actionlint ];
      };
    };
}
