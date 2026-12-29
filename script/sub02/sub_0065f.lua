Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  local local5 = 0
  LoadMesData("s0065.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1001-1008
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  local1.UNITID = 89
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  DispExtraCharacter(false)
  local1.NAZO = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.NAZO, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("怪しい老人", "Suspicious Old Man　", "Suspicious Old Man　", local1.NAZO)
  local2, local3, local4 = GetUnitPos(local1.NAZO)
  SetUnitPos(0, local2 + 0.2, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.NAZO, 1)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(100)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.NAZO)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  local1.ITEM_TYPE = 3
  local1.INDEX = 141
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    SetBranch(0)
    SetMes(32)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      if GetItemNum(0, 13) >= 1 then
        SetBranch(0)
        SetMes(35)
        WaitTime(0.5)
        if GetBranchResult() == 0 then
          SetMes(36)
          WaitTime(0.5)
          Fadeout(true, false, 1, 60)
          WaitFade()
          SetUnitDisp(local1.NAZO, false)
          SetUnitShadowDisp(local1.NAZO, false)
          OnGameFlag(1240)
          Fadein(true, false, 60)
          WaitFade()
          WaitTime(0.5)
          PlaySe(4, 127)
          SetMes(37)
          WaitTime(0.5)
          AddItem(3, 142, 1)
          SubItem(0, 13, 1)
          SetMes(38)
          WaitTime(0.5)
          local5 = 1
        else
          SetMes(39)
          WaitTime(0.5)
          SetMes(40)
          WaitTime(0.5)
          SetMes(41)
          WaitTime(0.5)
          StartEmotion(0, 0, 96, true)
          WaitTime(0.5)
          EndEmotion(0)
          SetMes(42)
          WaitTime(0.5)
          SetMes(43)
          WaitTime(0.5)
          SetMes(44)
          WaitTime(0.5)
          SetMes(45)
          WaitTime(0.5)
          Fadeout(true, false, 1, 60)
          WaitFade()
          SetUnitDisp(local1.NAZO, false)
          SetUnitShadowDisp(local1.NAZO, false)
          OnGameFlag(1240)
          Fadein(true, false, 60)
          WaitFade()
          WaitTime(0.5)
          PlaySe(4, 127)
          SetMes(46)
          WaitTime(0.5)
          AddItem(3, 142, 1)
          SubItem(0, 13, 1)
          SetMes(47)
          WaitTime(0.5)
          local5 = 1
        end
        AddClearQuestCnt()
        AddGuildFame(200)
      else
        SetMes(10)
        WaitTime(0.5)
      end
    else
      SetMes(33)
      WaitTime(0.5)
    end
  else
    SetMes(48)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  DispExtraCharacter(true)
  UnloadUnit(local1.NAZO)
  if SearchUnitID(20, local1.UNITID) ~= -1 and local5 == 1 then
    UnloadUnit(SearchUnitID(20, local1.UNITID))
  end
  ClearTalkInfo()
  UnloadMesData()
  PlayBgm(3)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
