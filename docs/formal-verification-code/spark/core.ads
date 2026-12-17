--  Abstract specification cores only; not a model of any concrete
--  implementation.  Proved with SPARK / GNATprove.
--
--  1. errata warning <=> an absent citation exists
--  2. identifier sameness is an equivalence relation (here: equality)
--  3. pin resolution is deterministic
--  4. a compliant published Sophaxis record has DOI + ORCID + moderation
--     and the manuscript is not retained
--  5. a standing self-correction-ledger entry has a refutation procedure

package Core
  with SPARK_Mode
is

   --  1. Citations: Present (I) = True iff citation I is present.
   subtype Citation_Index is Positive range 1 .. 8;
   type Citation_Array is array (Citation_Index) of Boolean;

   function Audit_Warn (Present : Citation_Array) return Boolean
     with Post =>
       Audit_Warn'Result =
         (for some I in Citation_Index => not Present (I));

   --  2. Identifier sameness.
   function Same_Id (A, B : Integer) return Boolean
     with Post => Same_Id'Result = (A = B);

   procedure Same_Id_Equivalence (A, B, C : Integer)
     with Post =>
       Same_Id (A, A)
       and then Same_Id (A, B) = Same_Id (B, A)
       and then (if Same_Id (A, B) and Same_Id (B, C)
                 then Same_Id (A, C));

   --  3. Pin resolution.
   subtype Pin is Integer range 0 .. 100_000;

   function Resolve_Pin (P : Pin) return Integer
     with Post => Resolve_Pin'Result = Integer (P) * 7919 + 13;

   procedure Resolve_Pin_Deterministic (P1, P2 : Pin)
     with Post =>
       (if P1 = P2 then Resolve_Pin (P1) = Resolve_Pin (P2));

   --  4. Sophaxis overlay rule.
   type Sophaxis_Record is record
      Doi       : Boolean;
      Orcid     : Boolean;
      Moderated : Boolean;
      Published : Boolean;
      Retained  : Boolean;
   end record;

   function Compliant (R : Sophaxis_Record) return Boolean
     with Post =>
       Compliant'Result =
         (((not R.Published)
           or else (R.Doi and R.Orcid and R.Moderated))
          and then not R.Retained);

   procedure Sophaxis_Rule (R : Sophaxis_Record)
     with Post =>
       (if Compliant (R) and R.Published
        then R.Doi and R.Orcid and R.Moderated and not R.Retained)
       and then (if Compliant (R) then not R.Retained)
       and then (if R.Published and not R.Doi then not Compliant (R));

   --  5. Self-correction ledger.
   type Ledger_Entry is record
      Standing                 : Boolean;
      Has_Refutation_Procedure : Boolean;
   end record;

   function Ledger_Ok (E : Ledger_Entry) return Boolean
     with Post =>
       Ledger_Ok'Result =
         ((not E.Standing) or else E.Has_Refutation_Procedure);

   procedure Ledger_Rule (E : Ledger_Entry)
     with Post =>
       (if Ledger_Ok (E) and E.Standing
        then E.Has_Refutation_Procedure)
       and then (if Ledger_Ok (E) and not E.Has_Refutation_Procedure
                 then not E.Standing);

end Core;
