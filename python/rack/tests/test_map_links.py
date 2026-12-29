"""Tests for the map links created by rack.maps (no maps are downloaded)."""

import os
import pathlib
import tempfile
import unittest

import rack.maps


class LinkMapTest(unittest.TestCase):

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.addCleanup(os.chdir, os.getcwd())
        os.chdir(tmp.name)
        # Layout of the test environments: env/x/mapcache -> ../../cache
        os.makedirs('cache')
        os.makedirs('env/x')
        os.symlink('../../cache', 'env/x/mapcache')
        os.chdir('env/x')
        self.cached = pathlib.Path('./mapcache/map.png')
        self.cached.write_text('map')

    def check(self, link, expected_target):
        rack.maps.link_map(self.cached, link)
        self.assertEqual(os.readlink(link), expected_target)
        self.assertEqual(pathlib.Path(link).read_text(), 'map')
        rack.maps.link_map(self.cached, link)  # an existing correct link is accepted

    def test_link_is_relative_and_keeps_directory_link(self):
        self.check('map.png', 'mapcache/map.png')

    def test_link_in_subdirectory(self):
        self.check('sub/map.png', '../mapcache/map.png')

    def test_link_behind_linked_directory(self):
        # "mapcache/.." is not "env/x", so names alone would give a wrong target
        self.check('mapcache/copy.png', 'map.png')


if __name__ == '__main__':
    unittest.main()
