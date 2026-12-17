// Dimensions in mm. Choose proximal, middle, distal, or set for a print layout.
part="set";
width=18; height=16; pin=2.8; radius=6;
tongue=7; clearance=0.3; moment=4.5; channel=2;
$fn=48;

module axle(x) {
    translate([x,0,0]) rotate([90,0,0]) cylinder(d=pin,h=width+2,center=true);
}
module passage(x1,x2,z) {
    translate([x1-0.01,0,z]) rotate([0,90,0]) {
        cylinder(h=x2-x1+0.02,d=channel);
        cylinder(h=1.5,d1=channel+3,d2=channel);
        translate([0,0,x2-x1-1.49]) cylinder(h=1.5,d1=channel,d2=channel+3);
    }
}
module boss(x,w){
    translate([x,0,0]) rotate([90,0,0]) cylinder(h=w,r=radius,center=true);
}
module segment(length,tip=false){
    end=tip?length:length-radius-clearance;
    difference(){
        union(){
            // Rounded tongue pivots inside the preceding segment's fork.
            boss(0,tongue);
            translate([0,-tongue/2,-radius]) cube([radius+1,tongue,2*radius]);
            translate([radius+clearance,-width/2,-height/2])
                cube([end-radius-clearance,width,height]);
            if(!tip) {
                boss(length,width);
                translate([length-radius-1,-width/2,-radius])cube([radius+1,width,2*radius]);
            }
        }
        axle(0);
        if(!tip){
            axle(length);
            translate([end,-tongue/2-clearance,-height])
                cube([radius*3,tongue+2*clearance,2*height]);
        }
        for(z=[-moment,moment]){
            passage(-radius,end,z);
            if(tip)translate([end-4,0,z])rotate([0,90,0])cylinder(d=4,h=5);
        }
    }
}
if(part=="set"||part=="proximal")segment(45);
if(part=="set"||part=="middle")translate([0,part=="set"?24:0,0])segment(28);
if(part=="set"||part=="distal")translate([0,part=="set"?48:0,0])segment(24,true);
