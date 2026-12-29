"""Tests for the command sequences composed by rack.vpr (rack is not executed)."""

import os
import tempfile
import unittest

import rack.log
import rack.vpr
from rack.cmdline import RackFormatter


class ComposeCommandTest(unittest.TestCase):

    def setUp(self):
        # compose_command() writes the GnuPlot script in the working directory
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.addCleanup(os.chdir, os.getcwd())
        os.chdir(tmp.name)

    def compose(self, *argv):
        parser = rack.vpr.build_parser()
        rack.log.add_parameters(parser)
        args = parser.parse_args(['volume.h5', '--QUANTITY', 'DBZH', *argv])
        tokens = rack.vpr.compose_command(args).to_token_list(RackFormatter())
        return args, tokens

    def test_image_outfile_is_drawn_by_gnuplot_only(self):
        for name in ('profile.png', 'profile.svg'):
            args, tokens = self.compose('--OUTFILE', name)
            self.assertEqual(args.gnuplot, name)
            self.assertTrue(args.exec)
            for cmd in ('--gRadarSector', '--gLinkImage', '--cCreate', '--gTitle'):
                self.assertNotIn(cmd, tokens)
            self.assertNotIn(name, tokens)  # rack does not write the image

    def test_gnuplot_option_implies_exec(self):
        args, tokens = self.compose('--gnuplot', 'out.png')
        self.assertTrue(args.exec)
        self.assertNotIn('--gRadarSector', tokens)

    def test_data_only(self):
        args, _ = self.compose('--OUTFILE', 'profile.mat')
        self.assertIsNone(args.gnuplot)
        self.assertFalse(args.exec)

    def test_two_plot_targets_are_rejected(self):
        with self.assertRaises(ValueError):
            self.compose('--OUTFILE', 'a.png', '--gnuplot', 'b.png')

    def test_product_creates_combined_svg(self):
        _, tokens = self.compose('--OUTFILE', 'a.svg', '--PRODUCT', 'pCappi,500')
        for cmd in ('--pCappi', '--cCreate', '--gRadarSector', '--gLinkImage'):
            self.assertIn(cmd, tokens)

    def test_product_with_png_outfile_is_rejected(self):
        with self.assertRaises(ValueError):
            self.compose('--OUTFILE', 'a.png', '--PRODUCT', 'pCappi,500')

    def test_sweep_defaults_to_lowest_elevation(self):
        _, tokens = self.compose('--OUTFILE', 'a.svg', '--PRODUCT', 'sweep')
        first_select = tokens[tokens.index('--select') + 1]
        self.assertIn('order=ELANGLE:MIN', first_select)
        # The plotted data keeps the user's (default) selection
        last_select = tokens[len(tokens) - tokens[::-1].index('--select')]
        self.assertNotIn('order=', last_select)


if __name__ == '__main__':
    unittest.main()
