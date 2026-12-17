// Read holes from left to right. The small notch identifies the 2.8 mm end.
$fn=60;
difference(){
    cube([60,16,5]);
    for(i=[0:5])translate([5+i*10,8,-1])cylinder(d=2.8+i*.1,h=7);
    translate([0,0,-1])cylinder(r=3,h=7);
}
