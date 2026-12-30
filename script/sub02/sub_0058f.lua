do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1001-1057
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

  local function TurnToUnit(unit, target) -- lines 1063-1093
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  DispMapModel(1, false)
  Fadeout(true, true, 0, 60)
  WaitFade()
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.VISERUK = LoadUnit(3, 5)
  local1.HOD1 = LoadUnit(19, 90)
  local1.HOD2 = LoadUnit(19, 90)
  local1.HOD3 = LoadUnit(19, 90)
  SetUnitPos(0, 0, 0.0078, 0.7)
  SetUnitPos(local1.RUCIFY, -0.4, 0.0078, 0.7)
  SetUnitPos(local1.VISERUK, 0.4, 0.0078, 0.7)
  SetUnitPos(local1.HOD1, -0.2, 0.0078, 1.3)
  SetUnitPos(local1.HOD2, 0, 0.0078, 1.3)
  SetUnitPos(local1.HOD3, 0.2, 0.0078, 1.3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.VISERUK, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.HOD1, 1.2)
  SetEventMoveSpeedRate(local1.HOD2, 1.2)
  SetEventMoveSpeedRate(local1.HOD3, 1.2)
  CharCameraMode(0)
  local2, local3, local4 = GetUnitPos(0)
  SetCameraPos(local2, local3, local4)
  LoadMesData("s0058.msg")
  RegistEnemyAnnihilationScript("/script/sub02/sub_0058h.lbn")
  ChangeCameraDist(130)
  Fadein(true, false, 60)
  MoveUnit(0, 0, 0, -1.4, true)
  MoveUnit(local1.RUCIFY, 0.1, 0, -1.6, true)
  MoveUnit(local1.VISERUK, -0.1, 0, -1.6, true)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.VISERUK)
  local2, local3, local4 = GetUnitPos(0)
  SetCameraPos(local2, local3, local4 + -0.25)
  SetMes(14)
  WaitTime(0.5)
  EventCameraMode()
  SetMes(15)
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(0)
  MoveUnit(local1.HOD2, local2, local3, local4 + 0.3, false)
  WaitMoveUnit(local1.HOD2)
  StartAutoEmotion(local1.VISERUK, 0, 1)
  PlaySe(41)
  SetUnitDir(local1.VISERUK, 0)
  WaitTime(1)
  SetMes(16)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  SetUnitDir(0, 5)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitMotion(0, 2)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  SetUnitMotion(local1.HOD2, 3)
  SetUnitFixMotionFlag(local1.HOD2, false)
  WaitTime(0.45)
  PlaySe(69)
  local2, local3, local4 = GetUnitPos(0)
  local1.cnt = 10
  while local1.cnt > 0 do
    local4 = local4 - 0.03
    SetUnitPos(0, local2, local3, local4)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitTime(1.2)
  PlayBgm(27)
  SetFieldBgmNo(27)
  MoveCamera(60, 0, 0, 0.5, true)
  local2, local3, local4 = GetUnitPos(local1.HOD2)
  MoveUnit(local1.HOD1, local2 + 0.3, local3, local4 + 0.3, false)
  MoveUnit(local1.HOD3, local2 - 0.3, local3, local4 + 0.3, false)
  WaitMoveUnit(local1.HOD1)
  WaitMoveUnit(local1.HOD3)
  SetMes(17)
  WaitTime(0.5)
  MoveCamera(30, 0, 0, -0.3, true)
  WaitMoveCamera()
  SetMes(18)
  WaitTime(0.5)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitMotion(local1.VISERUK, 2)
  WaitTime(1.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  local2, local3, local4 = GetUnitPos(local1.HOD1)
  SetUnitPos(local1.HOD1, local2 + 0.1, local3, local4 + 0.5)
  local2, local3, local4 = GetUnitPos(local1.HOD2)
  SetUnitPos(local1.HOD2, local2, local3, local4 + 0.5)
  local2, local3, local4 = GetUnitPos(local1.HOD3)
  SetUnitPos(local1.HOD3, local2 - 0.1, local3, local4 + 0.5)
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.RUCIFY)
  OffGameFlag(4000)
  HideParty(1, false)
  HideParty(2, false)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(camera) -- Original bug: camera is nil
  Fadein(true, true, 60)
  WaitFade()
end
