Fadeout(true, true, 0, 60)
WaitFade()
StopBgm(120)
WaitFrame(60)
PlayBgm(13)
do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0004g.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1015-1029
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.UNITID = 16
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.15
  DispExtraCharacter(false)
  local1.JDE = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.JDE, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ジェイド ", "Jade　", "Jade　", local1.JDE)
  local2, local3, local4 = GetUnitPos(local1.JDE)
  SetUnitPos(0, local2 - 0.35, local3, local4 + 0.35)
  SetUnitDir(0, 2)
  SetUnitDir(local1.JDE, 0)
  local1.camera = GetCameraDist()
  ChangeCameraDist(120)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.JDE)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.3)
  SetMes(1)
  WaitTime(0.5)
  StartEmotion(local1.JDE, 0, 96, true)
  WaitTime(1)
  EndEmotion(local1.JDE)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.3)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.3)
  SetMes(4)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.JDE)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(2)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
