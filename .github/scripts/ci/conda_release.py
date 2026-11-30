#!/usr/bin/env python3
"""Collect and publish the tested Conda artifacts from one workflow run."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
from urllib.request import urlopen


def collect(matrix, directory):
    packages = []
    releases = set()
    for variant in matrix["include"]:
        platform = variant["platform"]
        mpi = variant["mpi"]
        openmp = variant["openmp"]
        artifact = directory / f"opflow-conda-{platform}-{mpi}-{openmp}"
        paths = list(artifact.rglob("*.conda"))
        if len(paths) != 1:
            raise ValueError(f"Expected one Conda package in {artifact}, found {len(paths)}")
        path = paths[0]
        pattern = rf"opflow-([\w.]+)-(mpi_{mpi}_openmp_{openmp}_h[0-9a-f]+_([0-9]+))\.conda"
        match = re.fullmatch(pattern, path.name)
        if match is None:
            raise ValueError(f"Package {path.name} does not match {artifact.name}")
        version, build, build_number = match.groups()
        releases.add((version, build_number))
        with path.open("rb") as archive:
            sha256 = hashlib.file_digest(archive, "sha256").hexdigest()
        packages.append({
            **variant,
            "name": path.name,
            "path": str(path),
            "version": version,
            "spec": f"opflow-dev::opflow={version}={build}",
            "sha256": sha256,
        })
    if len(releases) != 1:
        raise ValueError("All package variants must share one version and build number")
    return packages


def publish(packages):
    token = os.environ.get("ANACONDA_API_TOKEN")
    if not token:
        raise ValueError("Set the ANACONDA_API_TOKEN secret before publishing")
    with urlopen("https://api.anaconda.org/package/opflow-dev/opflow", timeout=30) as response:
        published = {record["basename"]: record for record in json.load(response)["files"]}

    pending = []
    for package in packages:
        basename = f"{package['platform']}/{package['name']}"
        existing = published.get(basename)
        if existing is None:
            pending.append(package)
        elif existing["sha256"] != package["sha256"] or "main" not in existing["labels"]:
            raise ValueError(f"Published file {basename} differs from this release; bump the build number")
        else:
            print(f"Already published: {basename}", flush=True)

    for package in pending:
        result = subprocess.run([
            "anaconda", "-t", token, "upload", "--user", "opflow-dev", "--label", "main",
            package["path"],
        ])
        if result.returncode:
            raise SystemExit(f"Upload failed for {package['name']} with status {result.returncode}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("manifest", type=Path)
    commands = parser.add_subparsers(dest="command", required=True)
    collect_args = commands.add_parser("collect")
    collect_args.add_argument("directory", type=Path)
    collect_args.add_argument("matrix", type=Path)
    commands.add_parser("publish")
    args = parser.parse_args()

    if args.command == "collect":
        packages = collect(json.loads(args.matrix.read_text()), args.directory)
        args.manifest.write_text(json.dumps(packages, indent=2) + "\n")
        return
    publish(json.loads(args.manifest.read_text()))


if __name__ == "__main__":
    main()
