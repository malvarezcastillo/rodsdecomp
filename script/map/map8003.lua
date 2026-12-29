local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -11.2
MapInfo.Camera.Z0 = -3.7
MapInfo.Camera.X1 = -3.8
MapInfo.Camera.Z1 = 3.6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -11,
  Y0 = -2,
  Z0 = 3.7,
  X1 = -4,
  Y1 = 2,
  Z1 = 3.9,
  Action = 0,
  MapType = 80,
  MapNo = 6,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 10,
  Y = 0,
  Z = 9
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2.6,
  Y = 0.0078,
  Z = -10.5
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(156) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre8003.lbn",
    X = -7.713135,
    Y = 0.0078,
    Z = -1.19873
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -8.5,
  Y = 0.0078,
  Z = 0
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.2,
  Y = 0.0078,
  Z = 0
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 49}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 43}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 44}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
if CheckGameFlag(660) == true and CheckGameFlag(663) == false and GetJobLevel(0) >= 20 and GetJob(0) == 15 then
  RegistFieldStartScript("/script/sub04/sub_0093g.lbn")
end
SetFieldBgmNo(4)
