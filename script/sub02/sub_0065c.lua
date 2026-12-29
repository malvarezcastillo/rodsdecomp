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
  SetBranch(0)
  SetMes(14)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if GetItemNum(1, 11) >= 1 then
      SetBranch(0)
      SetMes(17)
      WaitTime(0.5)
      if GetBranchResult() == 0 then
        SetMes(18)
        WaitTime(0.5)
        Fadeout(true, false, 1, 60)
        WaitFade()
        OffGameFlag(1235)
        OffGameFlag(1236)
        SetUnitAlpha(local1.NAZO, 0, 0.1)
        local5 = 1
        AddItem(22, 12, 1)
        AddItem(1, 5, 1)
        Fadein(true, false, 60)
        WaitFade()
        WaitTime(0.3)
        MoveUnit(0, -0.1, 0, -0.1, true)
        StartEmotion(0, 15, 96, true)
        SetMes(52)
        WaitTime(0.5)
        EndEmotion(0)
        WaitTime(0.5)
      else
        SetMes(19)
        WaitTime(0.5)
        SubItem(1, 11, 1)
        SetUnitAlpha(local1.NAZO, 0, 0.5)
        PlaySe(521)
        WaitTime(0.3)
        StartEmotion(0, 15)
        SetMes(52)
        WaitTime(0.5)
        EndEmotion(0)
        WaitTime(0.5)
        StartAutoEmotion(0, 10, 1.2)
        WaitTime(1.5)
        OnGameFlag(1237)
        local5 = 1
      end
    else
      SetMes(10)
      WaitTime(0.5)
    end
  else
    SetMes(15)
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
