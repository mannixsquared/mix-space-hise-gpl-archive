 const var laf = Engine.createGlobalScriptLookAndFeel();
 
 laf.registerFunction("drawToggleButton", function(g, obj)
 {
	 if (obj.value) {
     	g.setColour(obj.itemColour2);
     } else {
     	g.setColour(Colours.withAlpha(obj.textColour, 0.3));
     }
     	
     g.fillEllipse([10, obj.area[3]/2-6, 10, 10]);
         
     g.setColour(Colours.withAlpha(obj.textColour, obj.value ? 1.0 : 0.3));
     g.setFont("Arial Bold", 12.0);
     g.drawAlignedText(obj.text, obj.area, "centred");
 });function onNoteOn()
{
	
}
 function onNoteOff()
{
	
}
 function onController()
{
	
}
 function onTimer()
{
	
}
 function onControl(number, value)
{
	
}
 