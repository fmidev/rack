rack \
	--cSize '640,768' \
	--cProj '3067' \
	--cBBox '-208000.0,6390000.0,1072000.0,7926000.0' \
	--cInit \
	--cMethod 'MAXIMUM' \
	--script '--select quantity=DBZH --cAdd' \
	--inputPrefix 'data/' \
	'202609261800_radar.polar.fianj.h5' \
	'202609261800_radar.polar.fikan.h5' \
	'202609261800_radar.polar.fikau.h5' \
	'202609261800_radar.polar.fikes.h5' \
	'202609261800_radar.polar.fikor.h5' \
	'202609261800_radar.polar.fikuo.h5' \
	'202609261800_radar.polar.filuo.h5' \
	'202609261800_radar.polar.finur.h5' \
	'202609261800_radar.polar.fipet.h5' \
	'202609261800_radar.polar.fiuta.h5' \
	'202609261800_radar.polar.fivih.h5' \
	'202609261800_radar.polar.fivim.h5' \
	--cExtract channels=DATA,WEIGHT:bbox= \
	--outputConf 'svg:paths=ABSOLUTE' \
	--gLinkImage 'map-fi.png' \
	--gAlign 'HORZ_FILL:VERT_FILL' \
	--paletteDefault \
	--imageTransp 'nodata=1,undetect=0' \
	--outputFile 'composite-fi_DATA.png' \
	--select 'quantity=QIND' \
	--outputFile 'composite-fi_WEIGHT.png' \
	--outputFile 'composite-fi.svg'
