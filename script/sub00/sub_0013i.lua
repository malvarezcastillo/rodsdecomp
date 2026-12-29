SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function local5() -- lines 1002-1064
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  local function local6(arg1, arg2) -- lines 1069-1073
    local1.a1, local1.b1, local1.c1 = GetUnitPos(arg1)
    MoveCamera(arg2, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function local7(arg3, arg4) -- lines 1078-1085
    local1.a, local1.b, local1.c = GetUnitPos(arg3)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg4)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function local8(arg5, arg6) -- lines 1087-1102
    local1.x1, local1.y1, local1.z1 = GetUnitPos(arg5)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(arg6)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(arg5, 1)
      else
        SetUnitDir(arg5, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(arg5, 2)
    else
      SetUnitDir(arg5, 3)
    end
  end

  DispExtraCharacter(false)
  local1.x, local1.y, local1.z = -13.653, 0.0078, -12.692383
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitDir(0, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("s0013i.msg")
  local1.camera = GetCameraDist()
  EventCameraMode()
  ChangeCameraDist(130)
  local6(0, 1)
  WaitTime(0.2)
  Fadein(true, false, 60)
  WaitFade()
  PlayBgm(5)
  SetFieldBgmNo(5)
  StartEmotion(0, 0)
  PlaySe(41)
  WaitTime(1)
  EndEmotion(0)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  AddItem(22, 8, 1)
  PlaySe(4, 127)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.3)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  local5()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OffGameFlag(4004)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(509)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
