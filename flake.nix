{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
  };

  outputs = { self, nixpkgs }:
    let
      pkgs = import nixpkgs {
        system = "x86_64-linux";
      };
      stdenv = pkgs.clangStdenv;
    in {
      packages.x86_64-linux.default = stdenv.mkDerivation {
        pname = "rjob";
        version = "0-unstable";
        hardeningDisable = [ "all" ]; # Fortify breaks relacy
        nativeBuildInputs = with pkgs; [
          cmake
          ninja
          gdb
        ];
      };
    };
}