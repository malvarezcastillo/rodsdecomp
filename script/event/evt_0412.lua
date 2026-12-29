do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 997-1053
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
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

  local function JumpUnit(unit, height) -- lines 1057-1079
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local local4 = GetCameraDist()
  ChangeCameraDist(130)
  LoadMesData("d0412.msg")
  local local5 = LoadUnit(20, 66)
  local local6 = LoadUnit(4, 19)
  SetUnitPos(0, -30, 0, 0)
  SetUnitPos(local5, -0.72, 0.0078, 0)
  SetUnitPos(local6, -0.14, 0.0078, 0.2)
  SetUnitDir(0, 1)
  SetUnitDir(local5, 1)
  SetUnitDir(local6, 1)
  SetEventMoveSpeedRate(0, 0.7)
  SetEventMoveSpeedRate(local5, 0.7)
  SetEventMoveSpeedRate(local6, 1)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local5)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local6)
  WaitTime(1)
  HideParty(1, true)
  HideParty(2, true)
  Fadein(true, false, 120)
  WaitTime(1)
  SetUnitPos(0, -15.03, 0.0078, -16.1)
  WaitFade()
  MoveUnit(0, -14, 0.0078, -15.1)
  WaitMoveUnit(0)
  SetUnitPos(local5, -15.03, 0.0078, -16.1)
  SetUnitPos(local6, -15.03, 0.0078, -16.1)
  StartEmotion(local6, 10)
  MoveUnit(local5, -14.3, 0.0078, -14.8)
  WaitTime(3)
  SetUnitDir(0, 3)
  WaitTime(1)
  StartEmotion(0, 1)
  WaitTime(0.5)
  SetUnitDir(local5, 3)
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(0)
  EventCameraMode()
  local local7, local8, local9 = GetUnitPos(0)
  SetCameraPos(local7, local8, local9 + -0.25)
  local7, local8, local9 = GetUnitPos(local6)
  MoveCamera(30, local7, local8, local9 + -0.25)
  WaitMoveCamera()
  SetMes(1)
  EndEmotion(local6)
  WaitTime(0.5)
  local7, local8, local9 = GetUnitPos(0)
  MoveCamera(30, local7, local8, local9 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  local7, local8, local9 = GetUnitPos(local6)
  MoveCamera(30, local7, local8, local9 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local6, 0)
  JumpUnit(local6, 0.4)
  WaitTime(0.3)
  EndEmotion(local6)
  SetMes(3)
  WaitTime(0.5)
  local7, local8, local9 = GetUnitPos(local5)
  local local10, local11, local12 = GetUnitPos(0)
  local7 = (local7 + local10) / 2
  local9 = (local9 + local12) / 2
  MoveCamera(30, local7, local8, local9 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local5, 1, 1)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  local7, local8, local9 = GetUnitPos(local6)
  MoveCamera(30, local7, local8, local9 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local6, 28)
  WaitTime(1)
  EndEmotion(local6)
  WaitTime(0.5)
  SetMes(6)
  SetEventMoveSpeedRate(local6, 0.8)
  MoveUnit(local6, -13, 0.0078, -13)
  local7, local8, local9 = GetUnitPos(local5)
  local10, local11, local12 = GetUnitPos(0)
  local7 = (local7 + local10) / 2
  local9 = (local9 + local12) / 2
  MoveCamera(60, local7, local8, local9 + -0.25)
  WaitMoveCamera()
  MoveUnit(local6, -12, 0.0078, -13)
  SetUnitDir(0, 0)
  SetUnitDir(local5, 2)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  SetUnitDir(local5, 1)
  WaitTime(1)
  StartEmotion(0, 1)
  StartEmotion(local5, 1)
  WaitTime(1.5)
  EndEmotion(0)
  EndEmotion(local5)
  MoveUnit(0, -13, 0.0078, -14)
  MoveUnit(local5, -12.5, 0.0078, -13)
  WaitTime(1)
  StartEmotion(0, 1)
  WaitTime(1)
  SetUnitDir(0, 3)
  local7, local8, local9 = GetUnitPos(0)
  MoveCamera(30, local7, local8, local9 + -0.25)
  WaitMoveCamera()
  MoveUnit(local5, -12.5, 0.0078, -13.5)
  WaitTime(1)
  EndEmotion(0)
  SetMes(7)
  SetUnitDir(local5, 3)
  SetUnitDir(local6, 3)
  SetMes(8)
  local7, local8, local9 = GetUnitPos(local6)
  MoveCamera(30, local7, local8, local9 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local6, 28, 1)
  JumpUnit(local6, 0.3)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(1.5)
  SetMes(10)
  WaitTime(1)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local5)
  UnloadUnit(local6)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  OffGameFlag(4000)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local4)
  OnGameFlag(14)
  Fadein(true, true, 60)
  WaitFade()
end
