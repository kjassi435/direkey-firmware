.PHONY: test release clean

test:
	python tools/build_release.py --test

release:
	python tools/build_release.py --out releases

clean:
	python -c "import shutil; shutil.rmtree('releases', ignore_errors=True)"
