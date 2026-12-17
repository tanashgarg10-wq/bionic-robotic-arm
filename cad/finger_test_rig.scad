// Loose bench components. Measure the horn pattern and drill to suit.
part="set"; $fn=64;
module pulley(){
    difference(){
        union(){
            cylinder(h=9,d=15);
            for(z=[0,4,8])translate([0,0,z])cylinder(h=1,d=19);
        }
        translate([0,0,-1])cylinder(h=12,d=4);
        for(a=[0,180])rotate([0,0,a])translate([5.4,0,-1])cylinder(h=12,d=1.7);
    }
}
module guide(){
    difference(){
        cube([14,18,18]);
        for(z=[4.5,13.5])translate([-1,9,z])rotate([0,90,0])cylinder(d=4.2,h=16);
    }
}
module knuckle(){
    difference(){
        cube([18,18,20]);
        translate([6,5.2,3])cube([14,7.6,19]);
        translate([12,-1,12])rotate([-90,0,0])cylinder(h=20,d=2.8);
        for(z=[7.5,16.5])translate([-1,9,z])rotate([0,90,0])cylinder(h=9,d=2);
    }
}
module base(){
    difference(){
        cube([145,46,5]);
        for(x=[8,45,90,134],y=[6,40])
            translate([x,y,-1])cylinder(h=7,d=3.3);
        for(x=[16,41],y=[12,32])
            translate([x,y,-1])cube([3,8,7]);
    }
}
if(part=="set"||part=="base")base();
if(part=="set"||part=="pulley")translate([14,65,0])pulley();
if(part=="set"||part=="guide")translate([35,55,0])guide();
if(part=="set"||part=="knuckle")translate([65,55,0])knuckle();
