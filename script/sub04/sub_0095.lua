Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 1001-1015
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PlacePartyNearHero() -- lines 1019-1075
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

  local local4, local5, local6
  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(120, 1)
  WaitCameraDist()
  local1.HEROINE = LoadUnit(1, 19)
  SetUnitPos(0, -0.11, 0.5078, 2.849)
  local4, local5, local6 = GetUnitPos(0)
  SetUnitPos(local1.HEROINE, local4 + 0.25, local5, local6)
  SetUnitDir(0, 2)
  SetUnitDir(local1.HEROINE, 2)
  EventCameraMode()
  local4, local5, local6 = GetUnitPos(0)
  SetCameraPos(local4 + 0.125, local5, local6 + -0.25)
  LoadMesData("s0095.msg")
  Fadein(true, false, 60)
  WaitFade()
  Fadeout(true, false, 1, 30)
  WaitFade()
  Fadein(true, false, 30)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetCameraPos(0, 2, -2.65)
  SetUnitPos(0, -0.3, 0.879, -2.4)
  SetUnitPos(local1.HEROINE, 0, 0.879, -2.4)
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  Fadeout(true, false, 1, 10)
  WaitFade()
  Fadein(true, false, 30)
  WaitFade()
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  MoveCamera(300, 0, -1.121, 0, true)
  Fadeout(true, false, 1, 10)
  WaitFade()
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(1)
  Fadeout(true, false, 1, 10)
  WaitFade()
  Fadein(true, false, 30)
  WaitFade()
  SetMes(5)
  WaitTime(0.5)
  Fadeout(true, false, 1, 10)
  WaitFade()
  Fadein(true, false, 30)
  WaitFade()
  SetMes(6)
  WaitTime(0.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  Fadein(true, false, 30)
  WaitFade()
  MoveCamera(30, 0, 0, -0.15, true)
  local1.frm = 15
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  local1.x01, local1.y, local1.z01 = GetUnitPos(local1.HEROINE)
  local1.x01 = 0
  local1.z01 = local1.z01 + 0.15
  SetUnitMotion(local1.HEROINE, 7)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  while local1.frm > 0 do
    local1.r = (15 - local1.frm) / 15
    local1.x = local1.x + (local1.x01 - local1.x) * local1.r
    local1.z = local1.z + (local1.z01 - local1.z) * local1.r
    SetUnitPos(local1.HEROINE, local1.x, local1.y, local1.z)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  SetUnitDir(0, 1)
  WaitTime(0.2)
  StartAutoEmotion(local1.HEROINE, 15, 1.2)
  SetMes(7)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 3)
  WaitTime(0.5)
  local4, local5, local6 = GetMidpoint(0, local1.HEROINE)
  MoveCamera(30, local4, local5, local6 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  CreateEffect(local1.x - 0.12, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(1)
  SetMes(8)
  WaitTime(0.5)
  AddItem(22, 38, 1)
  PlaySe(4, 127)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  AddGuildFame(200)
  AddClearQuestCnt()
  UnloadUnit(local1.HEROINE)
  DispExtraCharacter(true)
  OffGameFlag(4001)
  OffGameFlag(4004)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  OnGameFlag(1870)
  Fadein(true, true, 60)
  WaitFade()
end
