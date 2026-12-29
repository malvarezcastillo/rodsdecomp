local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 0.25,
  Y = 0,
  Z = 1.3,
  Radius = 0.2,
  Action = 1,
  MapType = 36,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.415,
  Y = 0.0078,
  Z = 0.7993
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 4,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub00/sub_0027b.lbn",
  X = -0.8591,
  Y = 0.0078,
  Z = 1.0346,
  Rot = 1
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 23,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub00/sub_0010a.lbn",
  X = 1.1215,
  Y = 0.0078,
  Z = -0.4978,
  Rot = 0
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 304 and CheckGameFlag(83) == true then
  SetFieldBgmNo(-1)
elseif GetGameProgress() == 400 and CheckGameFlag(344) == false then
  SetFieldBgmNo(-1)
else
  SetFieldBgmNo(2)
end
