Content.makeFrontInterface(730, 450);

Content.getComponent("Threshold").setControlCallback(onThresholdControl);
Content.getComponent("Ratio").setControlCallback(onRatioControl);
Content.getComponent("Attack").setControlCallback(onAttackControl);
Content.getComponent("Release").setControlCallback(onReleaseControl);
Content.getComponent("Smoothing").setControlCallback(onSmoothingControl);
Content.getComponent("MidSide").setControlCallback(onMidSideControl);
Content.getComponent("HP").setControlCallback(onHPControl);
Content.getComponent("HPFreq").setControlCallback(onHPFreqControl);
Content.getComponent("LPFreq").setControlCallback(onLPFreqControl);
Content.getComponent("SideChainEQ").setPaintRoutine(sideChainPaint);

const var ThresholdValue = Content.getComponent("ThresholdValue");
const var RatioValue = Content.getComponent("RatioValue");
const var AttackValue = Content.getComponent("AttackValue");
const var ReleaseValue = Content.getComponent("ReleaseValue");
const var SmoothingValue = Content.getComponent("SmoothingValue");
const var SideChainEQ = Content.getComponent("SideChainEQ");
const var HPFreq = Content.getComponent("HPFreq");
const var LPFreq = Content.getComponent("LPFreq");
const var HPButton = Content.getComponent("HP");
const var LPLabel = Content.getComponent("LPLabel");
const var HPLabel = Content.getComponent("HPLabel");

const var MidSide = Synth.getEffect("MidSide");
const var EQ = Synth.getEffect("EQ");

inline function onThresholdControl(component, value)
{	
	local v = Engine.doubleToString(value, 2) + " dB";
	MidSide.setAttribute(MidSide.Threshold, value);
	ThresholdValue.set("text", v);	
};

inline function onRatioControl(component, value)
{
	local v = Engine.doubleToString(value, 1);
	MidSide.setAttribute(MidSide.Ratio, value);
	RatioValue.set("text", v);
};


inline function onAttackControl(component, value)
{
	local v = Engine.doubleToString(value, 1) + " ms";
	MidSide.setAttribute(MidSide.Attack, value);
	AttackValue.set("text", v);
};


inline function onReleaseControl(component, value)
{
	local v = Engine.doubleToString(value, 1) + " ms";
	MidSide.setAttribute(MidSide.Release, value);
	ReleaseValue.set("text", v);
};


inline function onSmoothingControl(component, value)
{
	local v = Engine.doubleToString(value, 1);
	MidSide.setAttribute(MidSide.Smoothing, value);
	SmoothingValue.set("text", v);
}

inline function onMidSideControl(component, value)
{
	local v = Engine.doubleToString(value, 1);
	MidSide.setAttribute(MidSide.MidSide, value);	
}


inline function onHPControl(component, value)
{
	EQ.setBypassed(!value);
	SideChainEQ.set("visible", value);
	HPFreq.set("visible", value);
	LPFreq.set("visible", value);
	HPLabel.set("visible", value);
	LPLabel.set("visible", value);
};

inline function onHPFreqControl(component, value)
{
	EQ.setAttribute(EQ.BandOffset * 0 + EQ.Freq, value);
	EQ.setAttribute(EQ.BandOffset * 1 + EQ.Freq, value);
	if (LPFreq.getValue() < value) {
		LPFreq.setValue(value);			
	}
	SideChainEQ.repaint();
};

inline function onLPFreqControl(component, value)
{
	EQ.setAttribute(EQ.BandOffset * 2 + EQ.Freq, value);
	EQ.setAttribute(EQ.BandOffset * 3 + EQ.Freq, value);
	if (HPFreq.getValue() > value) {
		HPFreq.setValue(value);	
	}
	SideChainEQ.repaint();
}

inline function sideChainPaint(g)
{		
	reg hpx = (20000 - 20) * (Math.log(HPFreq.getValue()) - Math.log(20)) / (Math.log(20000) - Math.log(20)) / 28.957;
	g.setGradientFill([Colours.withAlpha(Colours.white, 0), 0, 0,
					   Colours.withAlpha(Colours.white, 0.1), hpx, 0,
					   false]);
	g.fillRect([0, 0, hpx, SideChainEQ.getHeight()]);	
	
	reg lpx = (20000 - 20) * (Math.log(LPFreq.getValue()) - Math.log(20)) / (Math.log(20000) - Math.log(20)) / 28.957;
	g.setGradientFill([Colours.withAlpha(Colours.white, 0.1), lpx, 0,
					   Colours.withAlpha(Colours.white, 0), SideChainEQ.getWidth(), 0,
					   false]);
	g.fillRect([lpx, 0, SideChainEQ.getWidth(), SideChainEQ.getHeight()]);
}

const var SettingsPanel = Content.getComponent("SettingsPanel");
const var SettingsButton = Content.getComponent("SettingsButton");

inline function onButton1Control(component, value)
{
	SettingsPanel.showControl(value);
};

SettingsButton.setControlCallback(onButton1Control);


function onNoteOn()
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
 